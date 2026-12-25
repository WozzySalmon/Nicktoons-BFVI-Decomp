import re,sys
from pathlib import Path
from collections import defaultdict
u=None;ro={}
for l in open('config/GU6E78/splits.txt'):
    if re.match(r'\S+:$',l.strip()) and not l.startswith('\t'): u=l.strip()[:-5]
    m=re.match(r'\s+\.(rodata|sdata2)\s+start:0x(\w+) end:0x(\w+)',l)
    if m: ro.setdefault(u,[]).append((int(m[2],16),int(m[3],16)))
sy={}
for l in open('config/GU6E78/symbols.txt'):
    m=re.match(r'(\S+) = \.(\w+):0x(\w+);',l)
    if m: sy[m[1]]=(int(m[3],16),m[2])
rows=[]
for p in sorted(Path('src/game').glob('*.cpp')):
    s=p.read_text(errors='replace'); un='game/'+p.stem
    for m in re.finditer(r'^extern[^;\n]*?\b(lbl_80[0-9A-F]{6})\b[^;\n]*;',s,re.M):
        a,sec=sy.get(m[1],(int(m[1][4:],16),'?'))
        own=any(lo<=a<hi for lo,hi in ro.get(un,[]))
        if sec=='rodata': rows.append((un,m[1],own,m[0]))
if __name__=='__main__':
    own=[r for r in rows if r[2]]
    print(len(rows),'rodata externs;',len(own),'in own unit, across',len({r[0] for r in own}),'units')
    k=defaultdict(int)
    for r in own: k[re.sub(r'lbl_\w+','L',r[3])]+=1
    for a,b in sorted(k.items(),key=lambda x:-x[1])[:25]: print(b,a)
    for r in rows:
        if not r[2]: print('foreign',r[0],r[3][:100])
