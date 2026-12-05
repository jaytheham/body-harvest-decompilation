#!/usr/bin/env bash
# Client for tools/agent-watch.ps1: queue a request, wait, print the log, exit with its code.
#   tools/agent-run.sh make
#   tools/agent-run.sh diff func_80092ADC_A1A8C func_80092BBC_A1B6C
# Env: AGENT_TIMEOUT (seconds, default 900)
set -u
root="$(cd "$(dirname "$0")/.." && pwd)"
q="$root/.agent/queue"; o="$root/.agent/out"
mkdir -p "$q" "$o"
hb="$root/.agent/heartbeat"
if [ ! -f "$hb" ] || [ $(( $(date +%s) - $(stat -c %Y "$hb") )) -gt 30 ]; then
  echo "agent-run: watcher not running (no recent .agent/heartbeat). Start tools/agent-watch.ps1." >&2
  exit 125
fi
id="$(date +%Y%m%d-%H%M%S)-$$"
printf '%s\n' "$*" > "$q/$id.tmp" && mv "$q/$id.tmp" "$q/$id.req"
deadline=$(( $(date +%s) + ${AGENT_TIMEOUT:-900} ))
while [ ! -f "$o/$id.done" ]; do
  if [ "$(date +%s)" -ge "$deadline" ]; then echo "agent-run: timed out waiting for $id" >&2; exit 124; fi
  sleep 1
done
sed 's/\x1b\[[0-9;]*m//g; s/\r$//; 1s/^\xEF\xBB\xBF//' "$o/$id.log" 2>/dev/null
exit "$(tr -dc 0-9 < "$o/$id.done")"
