#!/bin/bash
# usage: run.sh <rom.z64> <rom.map> <out.json>
# Needs ares-test (linux-headless preset) built with ares-test-read-memory.patch applied.
rom=$1; map=$2; out=$3
addr(){ tr -d "\r" < "$map" | grep -E "^ +0x[0-9a-f]+ +$1$" | head -1 | awk '{print $1}'; }
ARES_AL_SERIAL=1 ${ARES_TEST:-./build_headless/test-runner/ares-test} "$(dirname "$0")/demo.js" "$rom" "$out" \
  $(addr cpuFramePrepTime) $(addr gfxTaskLatency) $(addr gameplayMode) $(addr showDemoText) $(addr D_80052ACA) $(addr D_80052A8C) 200 angrylion --timeout 100000
# then: python3 table.py before.json after.json
