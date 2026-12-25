#!/bin/bash
# save.sh "message": commit every change under the project's source/config paths, push, keep new baseline
cd /root/projects/Nicktoons_BFVI_Decomp
ninja > /tmp/cl_save.txt 2>&1 || { echo "build failed"; exit 1; }
[ "$(cd build/GU6E78 && sha1sum main.dol vmtext.bin | cut -c1-8 | tr '\n' ' ')" = "d7edf430 4765439b " ] || { echo "hashes differ"; exit 1; }
git add -- config/GU6E78 include src configure.py docs README.md tools
git status --short | grep -v '^[AMDR] ' 
git commit -q -m "$1

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>" && git push -q 2>&1 | tail -2; git log --oneline -1; git show --stat HEAD | tail -1
python3 /dev/shm/cl_link/reg.py --save | tail -1
cp build/GU6E78/report.json /tmp/report_base.json
