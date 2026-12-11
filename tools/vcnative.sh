#!/bin/zsh
# Usage: tools/vcnative.sh <CL.EXE|LINK.EXE> [args...]   (or --where: print the folder of the native programs it uses)
# Visual C++ 5.0 SP3's CL (with its front ends C1.DLL and C1XX.DLL), C2, LINK and CVTRES, translated to native
# arm64 code by tools/native/setup.py (never committed: they are Microsoft's programs in another form). Same
# arguments and output as tools/vc5.sh, without CrossOver. tools/vc.py uses it when LOCO_TOOLS=native.
# It uses NATIVE_DIR if it's set, else build/native (python3 tools/native/setup.py makes it from reference/msvc50sp3;
# it can always be made again, unlike reference/).
root=${0:A:h:h}
case ${1:u} in
  --WHERE|CL.EXE|LINK.EXE) ;;
  *) echo "vcnative.sh: only CL.EXE and LINK.EXE are available" >&2; exit 2 ;;
esac
dir=${NATIVE_DIR:-$root/build/native}
dir=${dir:a}
for p in cl c2 link cvtres; do
  [[ -x $dir/bin/$p ]] || { echo "vcnative.sh: there are no native tools in $dir (bin/$p is missing). Run: python3 tools/native/setup.py" >&2; exit 2; }
done
bin=$dir/bin
[[ $1 == --where ]] && { echo $bin; exit }
tool=${1:u}; shift
vc="Z:${${root:A}//\//\\}\\reference\\msvc50sp3\\VC"
# the temp folder has the name it has in the CrossOver bottle: CL makes its temp file names from it, and
# their lengths change how the heap is reused, which can change the order of some symbols in an object
mkdir -p $dir/c/users/crossover/AppData/Local/Temp || exit 2
tmp='C:\users\crossover\AppData\Local\Temp'
# HARD LIMITS (never remove): the kernel enforces them on the program and on everything it starts (CL starts C2,
# LINK starts CVTRES), also after whatever started it has died: seconds of CPU, the size of any one file, no core.
# A compile takes under a second and writes under 3 MB; the game's link writes about 2 MB.
# VC_CPU_SECONDS / VC_FILE_MB can lower them, or raise them up to 3600 s / 8192 MB.
cpu=${VC_CPU_SECONDS:-300}; (( cpu >= 1 && cpu <= 3600 )) || cpu=300
fmb=${VC_FILE_MB:-256}; (( fmb >= 1 && fmb <= 8192 )) || fmb=256
ulimit -t $cpu 2>/dev/null; ulimit -f $(( fmb * 2048 )) 2>/dev/null; ulimit -c 0 2>/dev/null
now_t=$(ulimit -t); now_f=$(ulimit -f)
[[ $now_t != unlimited && $now_t -le $cpu && $now_f != unlimited && $now_f -le $(( fmb * 2048 )) ]] || { echo "vcnative.sh: could not set the CPU and file size limits (have: $now_t s, $now_f blocks): not starting the program" >&2; exit 2; }
prog=${tool:l}; prog=${prog%.exe}
NATIVECC_BIN=$bin NATIVECC_DRIVE_C=$dir/c NATIVECC_EXE="$vc\\BIN\\$tool" INCLUDE="$vc\\INCLUDE" LIB="$vc\\LIB" TMP=$tmp TEMP=$tmp exec $bin/$prog "$@"
