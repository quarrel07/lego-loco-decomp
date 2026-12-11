#!/usr/bin/env python3
"""How the build runs a Visual C++ 5.0 program (CL.EXE, LINK.EXE): directly on Windows, through CrossOver elsewhere,
or as native arm64 programs on a Mac (LOCO_TOOLS=native).

    command('CL.EXE', ...)   the argument list that runs the tool (tools/vc5.sh TOOL on macOS)
    env(tool_dir=None)       the environment it needs (Windows: INCLUDE, LIB and PATH; macOS: VC5_TOOL_DIR)
    winpath(p)               a file's name as the tool sees it (macOS: Wine's Z: drive)

The tools are Visual C++ 5.0 with Service Pack 3 in reference/msvc50sp3/VC/{BIN,INCLUDE,LIB}. tool_dir runs the
program from another folder (tools/link_crt.py: LINK.EXE beside Visual C++ 5.0's own C runtime).

LOCO_TOOLS chooses the route: windows (the default on Windows), crossover (the default elsewhere: tools/vc5.sh) or
native (tools/vcnative.sh: the same programs translated to arm64 by tools/native/setup.py; NATIVE_DIR names their
folder, else build/native). Every route gives the same files."""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WINDOWS = os.name == 'nt'
VC = os.path.join(ROOT, 'reference', 'msvc50sp3', 'VC')


BOTTLE = os.environ.get('LOCO_BOTTLE') or 'LegoLoco VC5'
ROUTES = ('windows', 'crossover', 'native')
TOOLS = os.environ.get('LOCO_TOOLS') or ('windows' if WINDOWS else 'crossover')
if TOOLS not in ROUTES:
    raise SystemExit('LOCO_TOOLS is %r: it must be one of %s' % (TOOLS, ', '.join(ROUTES)))


def crossover():
    """CrossOver's bin folder (LOCO_CROSSOVER, else /Applications or ~/Applications), or None"""
    for app in (os.environ.get('LOCO_CROSSOVER'), '/Applications/CrossOver.app', '/Applications/CrossOver/CrossOver.app',
                os.path.expanduser('~/Applications/CrossOver.app')):
        b = app and os.path.join(app, 'Contents', 'SharedSupport', 'CrossOver', 'bin')
        if b and os.access(os.path.join(b, 'wineloader'), os.X_OK):
            return b
    return None


def bottle():
    return os.path.expanduser('~/Library/Application Support/CrossOver/Bottles/' + BOTTLE)


def winpath(p):
    p = os.path.abspath(p)
    return p if WINDOWS else 'Z:' + p.replace('/', '\\')


_started = False


def start_wine():
    """macOS: start the bottle's Wine once, with nothing attached to its input and output, and keep it running
    until 30 s after the last program. Wine's own background programs (services.exe, plugplay.exe) otherwise
    start with the first compile's output pipe and hold it until Wine stops, so every compile waits for that."""
    global _started
    if TOOLS != 'crossover' or _started or not crossover() or not os.path.isdir(bottle()):
        return
    _started = True
    import subprocess, procguard
    quiet = dict(stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    subprocess.run(procguard.limited([os.path.join(crossover(), 'wineserver'), '-p30'], 3600, 16),
                   env=dict(os.environ, WINEPREFIX=bottle()), timeout=60, **quiet)
    subprocess.run(command('CL.EXE'), env=env(), timeout=120, **quiet)


def command(tool, *args, tool_dir=None):
    start_wine()
    if TOOLS == 'windows':
        return [os.path.join(tool_dir or os.path.join(VC, 'BIN'), tool)] + list(args)
    if TOOLS == 'native':        # tool_dir isn't needed: the native LINK's qsort is Visual C++ 5.0's own
        return [os.path.join(ROOT, 'tools', 'vcnative.sh'), tool] + list(args)
    return [os.path.join(ROOT, 'tools', 'vc5.sh'), tool] + list(args)


def env(tool_dir=None, base=None):
    e = dict(os.environ if base is None else base)
    if WINDOWS:
        e['INCLUDE'] = os.path.join(VC, 'INCLUDE')
        e['LIB'] = os.path.join(VC, 'LIB')
        e['PATH'] = os.path.join(VC, 'BIN') + os.pathsep + e.get('PATH', '')
    elif tool_dir and TOOLS == 'crossover':
        e['VC5_TOOL_DIR'] = tool_dir
    return e
