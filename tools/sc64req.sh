#!/bin/bash
# Send a request to the Windows SC64 bridge and wait for the result.
# Usage: tools/sc64req.sh deployer <args...>      (TIMEOUT=sec env, default 60)
#        tools/sc64req.sh build <us|eu> [nonmatching|matching] [DEFINE...]   (e.g. build eu nonmatching SC64_PROFILE; add f3dex3 for the US F3DEX3 renderer)
#        tools/sc64req.sh power on|off|status   (N64 smart plug, tools/tuya_plug.py)
#        tools/sc64req.sh result <id>            (fetch a request that outlived WAIT)
# WAIT=sec limits how long this script waits (default 150, under the device shell's 180 s cap).
set -e
cd "$(dirname "$0")/.."
d=tools/windows/sc64/bridge; mkdir -p $d
id=$(date +%s%N); t=${TIMEOUT:-60}
case "$1" in
  deployer) shift; python3 -c 'import json,sys;print(json.dumps({"action":"deployer","args":sys.argv[2:],"timeout":int(sys.argv[1])}))' "$t" "$@" > $d/$id.tmp ;;
  build) python3 -c 'import json,sys;print(json.dumps({"action":"build","version":sys.argv[2],"nonMatching":sys.argv[3]=="nonmatching","defines":[d for d in sys.argv[4:] if d!="f3dex3"],"f3dex3":"f3dex3" in sys.argv[4:],"timeout":int(sys.argv[1])}))' "${TIMEOUT:-900}" "$2" "${3:-matching}" "${@:4}" > $d/$id.tmp ;;
  result) id=$2 ;;
  power) echo "{\"action\":\"power\",\"state\":\"$2\",\"timeout\":30}" > $d/$id.tmp ;;
  stop) echo '{"action":"stop"}' > $d/$id.tmp ;;
  *) echo "usage: $0 deployer|build|stop ..." >&2; exit 2 ;;
esac
[ "$1" != result ] && mv $d/$id.tmp $d/$id.req.json
for i in $(seq 1 $(( ${WAIT:-150} * 5 ))); do
  [ -f $d/$id.done.json ] && break; sleep 0.2
  if [ $i -eq 25 ] && [ -f $d/$id.req.json ]; then echo "bridge not picking up requests (is tools/sc64-bridge.cmd running?)" >&2; fi
done
[ -f $d/$id.done.json ] && [ -f $d/$id.out.txt ] && cat $d/$id.out.txt
cat $d/$id.done.json 2>/dev/null || { echo "still running; fetch later with: $0 result $id" >&2; exit 3; }
