#!/bin/bash
# on.sh UNIT... : mark units Matching in the real tree, full build + every check
cd /root/projects/Nicktoons_BFVI_Decomp
for u in "$@"; do python3 tools/unstub.py game/$u >/dev/null 2>&1; sed -i "s#Object(NonMatching, \"game/$u.cpp\"#Object(Matching, \"game/$u.cpp\"#" configure.py; done
(python3 configure.py && ninja) > /tmp/cl_b.txt 2>&1 || { echo BUILD-FAIL; grep -E "\.cpp:[0-9]+:|FAILED|undefined" /tmp/cl_b.txt | head; }
grep -E "All:|Code:" /tmp/cl_b.txt | head -2
python3 tools/check_link.py > /tmp/cl_c1 2>&1 & tools/report_diff.py ${BASE:-/tmp/report_base.json} build/GU6E78/report.json > /tmp/cl_c2 2>&1 & (cd build/GU6E78 && sha1sum main.dol vmtext.bin) & wait; tail -1 /tmp/cl_c1; grep -v "renamed?" /tmp/cl_c2 | tail -${N:-8}
