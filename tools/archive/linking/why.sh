#!/bin/bash
# why.sh SLOT UNIT: full linker output when a unit does not link
cd /dev/shm/cl_link/t$1; export TMP=$PWD-tmp TMPDIR=$PWD-tmp
sed -i "s#Object(NonMatching, \"game/$2.cpp\"#Object(Matching, \"game/$2.cpp\"#" configure.py
(python3 configure.py && ninja) 2>&1 | grep -vE "^\[|bytes \(|WARN|fuzzy" | cut -c1-260 | tail -12
sed -i "s#Object(Matching, \"game/$2.cpp\"#Object(NonMatching, \"game/$2.cpp\"#" configure.py; touch config/GU6E78/splits.txt
