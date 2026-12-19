#!/bin/bash
# Profile Body Harvest on real hardware through a SummerCart64 (docs/sc64-hardware-profiling.md).
# Needs the Windows bridge running (double-click tools/sc64-bridge.cmd).
#
# Usage: tools/sc64-profile.sh [-b] [-v us|eu] [-d|-B level] [-D DEFINE]... [-n|-P] <seconds> <output prefix>
#   -b  rebuild the SC64_PROFILE ROM first      -v  version (default eu)
#   -d  build with BOOT_TO_DEMO: boot straight into the looping Greece attract demo (no controller needed)
#   -B  build with BOOT_TO_BOSS=level: boot straight into that level's boss fight with scripted input
#   -D  extra C define for the build (repeatable)
#   -P  upload, then power-cycle the N64 (smart plug) instead of a soft reboot: a clean start for the
#       video hardware and RDP, which a soft reboot does not reset
#   -n  don't upload/reboot; capture from the build that is already running
# seconds <= 140 (one device-shell call). Output: <prefix>.log/.csv/.md
set -e
cd "$(dirname "$0")/.."
build=0; version=eu; upload=1; extra=; powercycle=0
while getopts "bv:dB:D:nP" o; do case $o in b) build=1;; v) version=$OPTARG;; d) extra="$extra BOOT_TO_DEMO";; B) extra="$extra BOOT_TO_BOSS=$OPTARG";; D) extra="$extra $OPTARG";; n) upload=0;; P) powercycle=1;; *) exit 2;; esac; done
shift $((OPTIND - 1))
secs=${1:?seconds}; prefix=${2:?output prefix}
dir=$([ "$version" = us ] && echo build || echo build.eu)
rom=$dir/bh.$version.sc64prof.z64
mkdir -p "$(dirname "$prefix")"
if [ $build = 1 ]; then
  WAIT=170 tools/sc64req.sh build $version SC64_PROFILE $extra | grep -q '"exitCode":  0' || { echo "build failed" >&2; exit 1; }
  cp $dir/bh.$version.z64 $rom
fi
if [ $upload = 1 ]; then
  if [ $powercycle = 1 ]; then
    TIMEOUT=60 tools/sc64req.sh deployer upload $rom --save-type eeprom4k | grep -v '^[{} ]'
    WAIT=40 tools/sc64req.sh power off >/dev/null 2>&1; sleep 3; WAIT=40 tools/sc64req.sh power on >/dev/null 2>&1; sleep 3
  else
    out=$(TIMEOUT=60 tools/sc64req.sh deployer upload --reboot $rom --save-type eeprom4k)
    echo "$out" | grep -v '^[{} ]'
    echo "$out" | grep -q "no response" && echo "warning: running ROM did not answer; use -P to power-cycle" >&2
  fi
fi
TIMEOUT=$secs WAIT=$((secs + 25)) tools/sc64req.sh deployer debug --no-writeback > "$prefix.log"
python3 tools/sc64_profile_report.py "$prefix.log" "$prefix"
