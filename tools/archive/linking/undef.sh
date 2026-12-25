#!/bin/bash
# undef.sh UNIT...: names an object needs that symbols.txt does not have (in the newest copy built)
cd /root/projects/Nicktoons_BFVI_Decomp
for u in "$@"; do o=$(ls -t build/GU6E78/src/game/$u.o /dev/shm/cl_link/t*/build/GU6E78/src/game/$u.o 2>/dev/null | head -1)
 echo "== $u: $(build/binutils/powerpc-eabi-nm $o | awk '$1=="U"{print $2}' | while read n; do grep -qF -- "$n = " config/GU6E78/symbols.txt || echo -n "$n "; done)"; done
