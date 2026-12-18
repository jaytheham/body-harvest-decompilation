#!/bin/bash
# hwrun.sh <rom> <prefix> [secs=85]: upload, power-cycle, capture, report
set -e
cd "$(dirname "$0")/../.."
rom=$1; prefix=$2; secs=${3:-85}
TIMEOUT=60 tools/sc64req.sh deployer upload $rom --save-type eeprom4k | grep -iE "error|warn" || true
WAIT=40 tools/sc64req.sh power off >/dev/null 2>&1; sleep 3; WAIT=40 tools/sc64req.sh power on >/dev/null 2>&1; sleep 3
TIMEOUT=$secs WAIT=$((secs + 25)) tools/sc64req.sh deployer debug --no-writeback > "$prefix.log"
python3 tools/sc64_profile_report.py "$prefix.log" "$prefix" >/dev/null
grep -E "DEMO_WINDOW" "$prefix.log" | head -3
