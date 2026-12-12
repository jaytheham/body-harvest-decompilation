#!/usr/bin/env bash
# Run from the repository root. Arguments are the ROM/ELF/output prefix, then the scenario arguments.
set -euo pipefail
prefix=$1
shift
profiler=tools/ares-cpu-profiler/prebuilt
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cp "$profiler/ares-test" "$work/ares-test"
chmod +x "$work/ares-test"
cp -r "$profiler/Firmware" "$work/"
cp "$prefix.z64" "$work/game.z64"
cp "$prefix.elf" "$work/game.elf"
ARES_AL_SERIAL=1 "$work/ares-test" 'docs/performance/2x terrain distance/scenario.js' \
  "$work/game.z64" "$prefix" "$@" --timeout 3600
