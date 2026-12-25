#!/bin/bash
# chk.sh UNIT...: fncmp every function of the units, show only what isn't verified
for u in "$@"; do (python3 tools/fncmp.py src/game/Unk7F$u.cpp --all -q > /dev/shm/cl_link/o/chk_$u.txt 2>&1) & done; wait
for u in "$@"; do echo "== $u: $(grep -c ' VERIFIED' /dev/shm/cl_link/o/chk_$u.txt) verified, $(grep -c MISSING /dev/shm/cl_link/o/chk_$u.txt) missing"; grep -v ' VERIFIED\|MISSING\|_GLOBAL_\|CreateTObject.*UNVER' /dev/shm/cl_link/o/chk_$u.txt | cut -c1-220; done
