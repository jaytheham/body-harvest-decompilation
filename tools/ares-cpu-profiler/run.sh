#!/bin/bash
# Headless CPU function profile of a Body Harvest ROM.
#
# usage: bash tools/ares-cpu-profiler/run.sh <rom.z64> <matching.elf> <outPrefix> [seconds=10] [script.js]
#   e.g. bash tools/ares-cpu-profiler/run.sh build/bh.us.z64 build/bh.us.elf build/cpuprof/greece 10
#
# The ELF must be the one the ROM was linked from, or every name is wrong (check: the ELF's
# PT_LOAD segments must equal the ROM bytes; see docs/cpu-profiling.md).
# Env: ARES_TEST=<path> to use a different ares-test build (default: prebuilt/ares-test, static
#      Linux x86-64). Needs python3 + pyelftools for the report (pip install pyelftools).
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
repo=$(cd "$here/../.." && pwd)
[ $# -ge 3 ] || { sed -n 2,11p "$0"; exit 2; }
rom=$(realpath "$1"); elf=$(realpath "$2"); out=$(realpath -m "$3")
secs=${4:-10}; script=$(realpath "${5:-$here/profile_greece.js}")
mkdir -p "$(dirname "$out")"

# Private run dir: the binary needs Firmware/ beside it and an exec bit (lost on some mounts),
# and the profiler loads <rom>.elf from next to the ROM.
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
if [ -n "${ARES_TEST:-}" ]; then bin=$ARES_TEST; else
  cp "$here/prebuilt/ares-test" "$work/ares-test"; chmod +x "$work/ares-test"
  cp -r "$here/prebuilt/Firmware" "$work/"; bin=$work/ares-test
fi
ln -s "$rom" "$work/game.z64"
ln -s "$elf" "$work/game.elf"

# ARES_AL_SERIAL: single-threaded Angrylion, ~2x faster wall time in small VMs (no effect on results)
# overlay code addresses (shift in non-matching builds), dumped so the report can name overlay code
bases=$(python3 "$here/analyze_profile.py" "$elf" --overlay-bases)

ARES_AL_SERIAL=1 "$bin" "$script" "$work/game.z64" "$out" "$secs" $bases --timeout 3600

extra=(); [ -f "$repo/symbol_addrs.us.txt" ] && extra=(--symbol-addrs "$repo/symbol_addrs.us.txt")
python3 "$here/analyze_profile.py" "$elf" "$out" "${extra[@]}" \
  --md "${out}_report.md" --csv "${out}_functions.csv" --top 40 > /dev/null
echo "report: ${out}_report.md   all functions: ${out}_functions.csv"
