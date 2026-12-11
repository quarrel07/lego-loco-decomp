#!/usr/bin/env python3
"""Start a child program so that it can never outlive its limits. Every program the build starts (a compiler, the
linker, a step of the build) goes through run() instead of subprocess.run().

What it guarantees, in layers (outside Windows):
1. The child runs in its own process group. On a timeout, on an exception, and when this tool is stopped
   (SIGTERM, SIGINT, normal exit), the WHOLE group is ended, not just the first program. (subprocess.run with
   timeout= ends only the program it started: a compiler that program started lives on.)
2. Kernel limits are set in the child before the program starts, by a small exec step (Python: setrlimit, then
   exec; not a preexec function, which Python documents as unsafe with threads): seconds of CPU, the size of any one
   file, and no core files. They are inherited by everything the child starts and still hold if this tool is
   killed outright, so an orphan ends by itself.
3. A watcher (a small shell in its own session) ends the child's group if this tool dies without cleaning up
   (SIGKILL), and exits by itself when the group is gone.
On Windows only the timeout holds: the child and everything it started are ended with taskkill /T. Windows has no
per-process CPU or file size limit without a job object, so those two are not enforced there.
tools/limits_test.py watches each limit trigger once.
"""
import atexit, os, signal, subprocess, sys, threading
if os.name != 'nt':
    import resource

CPU_SECONDS = 300      # default CPU limit per process
FILE_MB = 256          # default size limit per file
_live, _lock, _hooked = set(), threading.Lock(), False


_EXEC = ('import os, resource, sys\n'
         'cpu, size = int(sys.argv[1]), int(sys.argv[2])\n'
         'for what, want in ((resource.RLIMIT_CPU, cpu), (resource.RLIMIT_FSIZE, size), (resource.RLIMIT_CORE, 0)):\n'
         '    hard = resource.getrlimit(what)[1]\n'
         '    want = want if hard == resource.RLIM_INFINITY or hard > want else hard\n'
         '    resource.setrlimit(what, (want, want))\n'
         'os.execvp(sys.argv[3], sys.argv[3:])\n')


def limited(cmd, cpu, file_mb):
    """cmd started through an exec step that sets its limits first: CPU seconds, bytes per file, no core files"""
    if os.name == 'nt':
        return list(cmd)
    return [sys.executable, '-E', '-c', _EXEC, str(cpu), str(file_mb << 20)] + list(cmd)


def watcher(group):
    """a shell in its own session: ends process group GROUP (TERM, then KILL 10 s later) once this Python is gone"""
    if os.name == 'nt':
        return None
    return subprocess.Popen(['/bin/sh', '-c', 'while kill -0 %d 2>/dev/null; do kill -0 -%d 2>/dev/null || exit 0; sleep 1; done; '
                             'kill -TERM -%d 2>/dev/null; sleep 10; kill -KILL -%d 2>/dev/null' % (os.getpid(), group, group, group)],
                            stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)


def kill_group(p):
    """end every process of p's group: SIGTERM, then SIGKILL after 3 s (Windows: taskkill /T /F)"""
    if os.name == 'nt':
        if p.poll() is None:
            subprocess.run(['taskkill', '/T', '/F', '/PID', str(p.pid)], capture_output=True)
        return
    for sig, wait in ((signal.SIGTERM, 3), (signal.SIGKILL, 3)):
        try:
            os.killpg(p.pid, sig)
        except (ProcessLookupError, PermissionError):
            return
        try:
            p.wait(timeout=wait)
        except subprocess.TimeoutExpired:
            pass
        try:
            os.killpg(p.pid, 0)       # anyone left in the group?
        except (ProcessLookupError, PermissionError):
            return


def stop_all(*_):
    with _lock:
        ps = list(_live)
    for p in ps:
        kill_group(p)


def _on_signal(sig, frame):
    stop_all()
    signal.signal(sig, signal.SIG_DFL)
    os.kill(os.getpid(), sig)


def _hook():
    global _hooked
    if _hooked:
        return
    _hooked = True
    atexit.register(stop_all)
    if threading.current_thread() is threading.main_thread():
        for sig in (signal.SIGTERM, signal.SIGINT, getattr(signal, 'SIGHUP', None)):     # no SIGHUP on Windows
            if sig is None:
                continue
            if signal.getsignal(sig) in (signal.SIG_DFL, signal.default_int_handler):
                signal.signal(sig, _on_signal)


def run(cmd, timeout, cwd=None, env=None, text=False, cpu=CPU_SECONDS, file_mb=FILE_MB, stdout=None, errors='replace'):
    """like subprocess.run(cmd, capture_output=True, timeout=timeout): returns a CompletedProcess, raises
    subprocess.TimeoutExpired after ending the child's whole process group. timeout is required. stdout: an open
    file to write the output to instead (stderr goes there too; the result then has no output)."""
    _hook()
    kw = dict(creationflags=subprocess.CREATE_NEW_PROCESS_GROUP) if os.name == 'nt' else dict(start_new_session=True)
    p = subprocess.Popen(limited(cmd, cpu, file_mb), cwd=cwd, env=env, stdin=subprocess.DEVNULL,
                         stdout=stdout or subprocess.PIPE, stderr=subprocess.STDOUT if stdout else subprocess.PIPE,
                         text=text, errors=errors if text else None, **kw)
    w = watcher(p.pid)
    with _lock:
        _live.add(p)
    try:
        out, err = p.communicate(timeout=timeout)
    except BaseException:
        kill_group(p)
        raise
    finally:
        kill_group(p)                 # leftovers of a child that itself exited normally
        with _lock:
            _live.discard(p)
        if w:
            w.kill()
            w.wait()
    return subprocess.CompletedProcess(cmd, p.returncode, out, err)


def selftest():
    import sys, tempfile, time
    ok = []
    d = tempfile.mkdtemp()
    # 1. timeout ends a grandchild too
    t0 = time.time()
    try:
        run(['/bin/sh', '-c', 'sleep 300 & echo $! > %s/pid; wait' % d], timeout=1)
        ok.append(False)
    except subprocess.TimeoutExpired:
        pid = int(open(d + '/pid').read())
        time.sleep(0.3)
        try:
            os.kill(pid, 0); ok.append(False)
        except ProcessLookupError:
            ok.append(True)
    # 2. the CPU limit ends a spinning child by itself (no timeout involved)
    r = run([sys.executable, '-c', 'while True: pass'], timeout=30, cpu=1)
    ok.append(r.returncode in (-signal.SIGXCPU, -signal.SIGKILL))
    # 3. the file limit stops a writer
    r = run([sys.executable, '-c', 'f=open(%r,"wb")\nwhile True: f.write(b"x"*65536)' % (d + '/big')], timeout=30, file_mb=1)
    ok.append(r.returncode != 0 and os.path.getsize(d + '/big') <= (1 << 20))
    # 4. a grandchild left behind by a child that exits normally is ended too
    run(['/bin/sh', '-c', 'sleep 300 >/dev/null 2>&1 & echo $! > %s/pid2' % d], timeout=10)
    time.sleep(0.3)
    try:
        os.kill(int(open(d + '/pid2').read()), 0); ok.append(False)
    except ProcessLookupError:
        ok.append(True)
    for f in os.listdir(d):
        os.remove(os.path.join(d, f))
    os.rmdir(d)
    print('procguard selftest: %d of %d (%.1f s)' % (sum(ok), len(ok), time.time() - t0), ok)
    return all(ok)


if __name__ == '__main__':
    import sys
    sys.exit(0 if selftest() else 1)
