#!/bin/bash
# reord.sh UNIT...: put a unit's definitions in original address order (splitunit with a single piece)
for u in "$@"; do
python3 - "$u" <<'P'
import re,sys,json
n='game/Unk7F'+sys.argv[1]; sp=open('config/GU6E78/splits.txt').read()
m=re.search(re.escape(n)+r'\.cpp:\n((?:\t.*\n)+)',sp)[1]
v=re.search(r'\.vmtext\s+start:(\S+)',m)[1]; r=re.search(r'\.rodata\s+start:(\S+) end:(\S+)',m)
first=open(f'src/{n}.cpp').read().split('\n')[0]
json.dump({"keep":n,"pieces":[{"name":n,"vm":v,"ro":[r[1],r[2]] if r else None,"desc":first if first.startswith('//') else '// '+n}]},open('/dev/shm/cl_link/ro.json','w'))
P
cp src/game/Unk7F$u.cpp /dev/shm/cl_link/v/reord_$u.cpp
python3 tools/splitunit.py game/Unk7F$u /dev/shm/cl_link/ro.json --write | tail -1
git diff --stat -- configure.py config/GU6E78/splits.txt | tail -1
done
