#!/bin/bash
# search.sh <units> <state in|-> <output prefix> <seconds> <trace>...: two searches side by side (see README.md)
units=$1; state=$2; out=$3; seconds=$4; shift 4
export FIXLAST=src/core/53F0.c.o,src/libultra/sched.c.o,src/core/FD80.c.o
export FIXLAST1=src/overlay_gameplay/outside/trigger.c.o PADMAX=${PADMAX:-4096}
for i in 1 2; do "$(dirname "$0")/search" "$units" "$state" "${out}_$i.st" "$seconds" $RANDOM "$@" > "${out}_$i.txt" & done
wait; cat "${out}"_[12].txt
