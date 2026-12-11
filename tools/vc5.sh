#!/bin/zsh
# Usage: tools/vc5.sh <CL.EXE|LINK.EXE> [args...]
# Runs a Visual C++ 5.0 program through CrossOver in the current folder, e.g.  tools/vc5.sh CL.EXE /nologo /c t.cpp
# The programs are Visual C++ 5.0 with Service Pack 3 laid over it, in reference/msvc50sp3/VC/{BIN,INCLUDE,LIB}
# (never commit them). VC5_TOOL_DIR=<folder>: run the program from that folder instead of BIN (tools/link_crt.py).
# CrossOver: LOCO_CROSSOVER, else /Applications or ~/Applications. The bottle "LegoLoco VC5" (LOCO_BOTTLE: another
# name) keeps it apart from other Windows programs; create it once with
#   cxbottle --bottle "LegoLoco VC5" --create --template win10_64
# Runs the program with Wine's loader directly (no cmd.exe).
set -e
root=${0:A:h:h}
cx=
for app in "$LOCO_CROSSOVER" /Applications/CrossOver.app /Applications/CrossOver/CrossOver.app ~/Applications/CrossOver.app; do
  [[ -n $app && -x $app/Contents/SharedSupport/CrossOver/bin/wineloader ]] && { cx=$app/Contents/SharedSupport/CrossOver/bin; break }
done
[[ -n $cx ]] || { echo "vc5.sh: CrossOver was not found (set LOCO_CROSSOVER to CrossOver.app's place)" >&2; exit 2; }
bottle="$HOME/Library/Application Support/CrossOver/Bottles/${LOCO_BOTTLE:-LegoLoco VC5}"
[[ -d $bottle ]] || { echo "vc5.sh: there is no CrossOver bottle \"${LOCO_BOTTLE:-LegoLoco VC5}\"" >&2; exit 2; }
vc="Z:${root//\//\\}\\reference\\msvc50sp3\\VC"
tool=$1; shift
# HARD LIMITS (never remove): kernel limits on the program and what it starts: 1800 s of CPU, 1 GB per file, no core.
ulimit -t 1800 2>/dev/null || true; ulimit -f $(( 1024 * 2048 )) 2>/dev/null || true; ulimit -c 0 2>/dev/null || true
[[ $(ulimit -t) != unlimited && $(ulimit -f) != unlimited ]] || { echo "vc5.sh: could not set the CPU and file size limits" >&2; exit 2; }
bin="$vc\\BIN"
[[ -n $VC5_TOOL_DIR ]] && bin="Z:${${VC5_TOOL_DIR:A}//\//\\}"
WINEPREFIX=$bottle WINEDEBUG=-all WINEPATH="$vc\\BIN" INCLUDE="$vc\\INCLUDE" LIB="$vc\\LIB" exec "$cx/wineloader" "$bin\\$tool" "$@"
