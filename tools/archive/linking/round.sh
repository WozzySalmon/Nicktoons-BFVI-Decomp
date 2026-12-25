#!/bin/bash
# round.sh: build, name matched functions, fix labels/data ranges, rebuild (each build only if something changed)
cd /root/projects/Nicktoons_BFVI_Decomp
now(){ echo $(( $(date +%s%N)/1000000 )); }; T0=$(now); t(){ echo -n " [$1 $(( $(now) - T0 ))ms]"; T0=$(now); }
b(){ (python3 configure.py && ninja) > /tmp/cl_ninja.txt 2>&1 || { grep -n "error\|FAILED" -A3 /tmp/cl_ninja.txt | head -40; exit 1; }; H=$(h); }
h(){ find config/GU6E78 configure.py src include -type f -newer /tmp/cl_ninja_stamp 2>/dev/null | head -1; }
st(){ cat config/GU6E78/symbols.txt config/GU6E78/splits.txt configure.py | sha1sum; }
(python3 configure.py && ninja -k 0) > /tmp/cl_ninja.txt 2>&1; grep -q "\.cpp:[0-9]*:" /tmp/cl_ninja.txt && grep "\.cpp:[0-9]*:" /tmp/cl_ninja.txt | head -20; t build; S=$(st)
python3 tools/fncmp_snapshot.py --stale > /dev/null 2>&1; t snapshot
python3 /dev/shm/cl_link/namesweep.py | grep "refused\|renamed"
[ "$S" = "$(st)" ] || b; t build; S=$(st)
python3 tools/labelsweep.py --apply | grep -v "^skip" | tail -3
python3 tools/dataranges.py --apply | tail -2 | head -1; t data
[ "$S" = "$(st)" ] || b; t build
grep "All:" /tmp/cl_ninja.txt || grep "All:" /tmp/cl_b.txt
