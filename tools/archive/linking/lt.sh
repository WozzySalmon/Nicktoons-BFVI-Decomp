#!/bin/bash
# lt.sh UNIT... : parallel link try of each unit (alone) in isolated copies, short report
W=/dev/shm/cl_link; rm -f $W/out/*; A=("$@"); n=${#A[@]}; k=$((n<8?n:8))
for ((s=0;s<k;s++)); do l=(); for ((i=s;i<n;i+=8)); do l+=(game/${A[i]}); done; $W/run.sh $s ${l[@]} & done; wait
for u in "$@"; do echo "== $u"; grep -v "^build/\|^FAILED\|ninja exit" $W/out/$u | cut -c1-140 | head -${L:-11}; done
