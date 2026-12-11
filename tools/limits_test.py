#!/usr/bin/env python3
"""Watch each limit of tools/procguard.py's run() (every program the build starts) end a small test program that breaks it.

Usage: python3 tools/limits_test.py      (macOS only: on Windows run() has only the time limit, with taskkill /T)
  - CPU time: an endless loop, with a limit of 1 second, is ended by the kernel
  - file size: a program that writes 4 MB, with a limit of 1 MB, is stopped at 1 MB
  - core files: the limit is 0 in the program run() starts
  - time limit: a program that waits, and one that it started, both end at the time limit (the whole group)
  - parent gone: a Python that runs a waiting program through run() is killed; the watcher ends the waiting program
  - and a program that stays inside the limits isn't stopped
Each waiting program holds one end of a pipe, and the test reads the other end: it closes when the last of them ends.
Writes only to build/limits_test/ and empties it. Exit status 0: every limit was seen to work."""
import os, select, shutil, signal, subprocess, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import procguard  # noqa: E402

OUT = os.path.join(ROOT, 'build', 'limits_test')
PY = sys.executable
failed = []


def check(what, ok, detail=''):
    print('%-4s %s%s' % ('ok' if ok else 'FAIL', what, (': ' + detail) if detail and not ok else ''), flush=True)
    if not ok:
        failed.append(what)


def closed_within(fd, seconds):
    """True if the pipe's write ends are all closed within SECONDS"""
    end = time.time() + seconds
    while time.time() < end:
        r, _, _ = select.select([fd], [], [], max(0, end - time.time()))
        if r and not os.read(fd, 1024):
            return True
    return False


def main():
    if os.name == 'nt':
        raise SystemExit('limits_test.py: macOS only')
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(OUT)

    t = time.time()
    code = procguard.run([PY, '-c', 'while True: pass'], 30, cpu=1).returncode
    check('CPU time: an endless loop ends at its 1-second limit', code == -signal.SIGXCPU and time.time() - t < 10, 'exit %s' % code)

    big = os.path.join(OUT, 'big.bin')
    code = procguard.run([PY, '-c', 'import sys; f = open(sys.argv[1], "wb")\nfor i in range(4): f.write(bytes(1 << 20)); f.flush()', big],
                         30, file_mb=1).returncode
    size = os.path.getsize(big) if os.path.exists(big) else -1
    check('file size: a 4 MB write stops at the 1 MB limit', code != 0 and size == 1 << 20, 'exit %s, %d bytes' % (code, size))

    out = procguard.run(['/bin/sh', '-c', 'ulimit -c'], 30, text=True).stdout.strip()
    check('core files: the limit is 0', out == '0', 'ulimit -c says %r' % out)

    r, w = os.pipe()
    t = time.time()
    try:
        procguard.run(['/bin/sh', '-c', 'sleep 60 & sleep 60', 'x'], 2, stdout=os.fdopen(os.dup(w), 'w'))
        stopped = False
    except subprocess.TimeoutExpired:
        stopped = True
    os.close(w)
    check('time limit: a waiting program and its child end at 2 seconds', stopped and closed_within(r, 10))
    os.close(r)

    r, w = os.pipe()
    parent = subprocess.Popen([PY, '-c', 'import os, sys; sys.path.insert(0, sys.argv[1]); import procguard\n'
                               'procguard.run(["/bin/sh", "-c", "sleep 60"], 120, stdout=os.fdopen(int(sys.argv[2]), "w"))',
                               os.path.join(ROOT, 'tools'), str(w)], pass_fds=(w,), start_new_session=True)
    os.close(w)
    time.sleep(2)
    parent.kill()
    parent.wait()
    check('parent gone: the watcher ends the waiting program (within 15 s)', closed_within(r, 15))
    os.close(r)

    code = procguard.run([PY, '-c', 'print(sum(range(10 ** 6)))'], 30, cpu=5, file_mb=1).returncode
    check('a program inside its limits runs to the end', code == 0, 'exit %s' % code)

    shutil.rmtree(OUT, ignore_errors=True)
    print('%d failed' % len(failed))
    sys.exit(1 if failed else 0)


if __name__ == '__main__':
    main()
