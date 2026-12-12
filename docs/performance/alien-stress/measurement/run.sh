#!/bin/bash
# Alien stress profile of a PERF_ALIEN_STRESS=1 build (see ../README.md).
# usage: bash docs/performance/alien-stress/measurement/run.sh <rom.z64> <elf> <map> <outPrefix> [gameFrames=300]
# Writes <outPrefix>_report.md/_functions.csv (per-function profile), _timers.json (game's own frame timers and
# alien counts) and _{start,mid,end}.png. Uses the prebuilt ares-test from tools/ares-cpu-profiler.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); repo=$(cd "$here/../../../.." && pwd); prof=$repo/tools/ares-cpu-profiler
rom=$(realpath "$1"); elf=$(realpath "$2"); map=$(realpath "$3"); out=$(realpath -m "$4"); frames=${5:-300}
mkdir -p "$(dirname "$out")"
addr(){ tr -d '\r' < "$map" | grep -E "^ +0x[0-9a-f]+ +$1$" | head -1 | awk '{print $1}'; }
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
cp "$prof/prebuilt/ares-test" "$work/"; chmod +x "$work/ares-test"; cp -r "$prof/prebuilt/Firmware" "$work/"
ln -s "$rom" "$work/game.z64"; ln -s "$elf" "$work/game.elf"
bases=$(python3 "$prof/analyze_profile.py" "$elf" --overlay-bases)
ARES_AL_SERIAL=1 "$work/ares-test" "$here/alien_stress.js" "$work/game.z64" "$out" "$frames" \
  $(addr D_80052A8C) $(addr gameplayMode) $(addr cpuFramePrepTime) $(addr gfxTaskLatency) $(addr alienInstances) $bases --timeout 3600
extra=(); [ -f "$repo/symbol_addrs.us.txt" ] && extra=(--symbol-addrs "$repo/symbol_addrs.us.txt")
python3 "$prof/analyze_profile.py" "$elf" "$out" "${extra[@]}" --md "${out}_report.md" --csv "${out}_functions.csv" --top 40 > /dev/null
echo "report: ${out}_report.md"
