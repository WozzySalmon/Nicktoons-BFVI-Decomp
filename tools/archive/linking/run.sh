#!/bin/bash
# run.sh SLOT UNIT... : link diagnostics in an isolated copy
S=/root/projects/Nicktoons_BFVI_Decomp; T=/dev/shm/cl_link/t$1; slot=$1; shift
mkdir -p $T $T-tmp; export TMP=$T-tmp TMPDIR=$T-tmp
rsync -a --delete --exclude=/.git --exclude=/build/dtk-src --exclude=/BFVI_Extracted_files --exclude=/.venv $S/ $T/
ln -sfn $S/BFVI_Extracted_files $T/BFVI_Extracted_files
cd $T
for u in "$@"; do timeout 240 python3 tools/linkdiag.py $u -n 4 > ../out/${u##*/} 2>&1; done
