import sys,json,re,subprocess,collections
sys.argv=[sys.argv[0]]+sys.argv[1:]
src=open('/dev/shm/cl_link/whynot.py').read().split("kinds=collections")[0]; exec(src)
rep=json.load(open('build/GU6E78/report.json'))
pct={u['name'][8:]:{f['name']:f.get('fuzzy_match_percent',0) for f in u.get('functions',[])} for u in rep['units']}
def sec(p):
    out=b''
    for l in dump(p,'.rodata').splitlines():
        m=re.match(r' ([0-9a-f]+) ((?:[0-9a-f]{2,8} ?){1,4})',l)
        if m: out+=bytes.fromhex(l[len(m[1])+2:len(m[1])+2+35].replace(' ',''))
    return out
B=collections.Counter(); 
for i in items: B[i['unit']]+=i['size']
sp=open('config/GU6E78/splits.txt').read()
rng={}
for m in re.finditer(r'^(\S+)\.cpp:\n((?:\t.*\n)+)',sp,re.M):
    r=re.search(r'\.rodata\s+start:0x(\S+) end:0x(\S+)',m[2]); 
    if r: rng[m[1]]=(int(r[1],16),int(r[2],16))
rows=[]
for n in units:
    (ta,_),(ca,_)=D[n]
    if n not in rng: rows.append((B[n],n,'NO RANGE')); continue
    t=sec(f'build/GU6E78/obj/{n}.o'); c=sec(f'build/GU6E78/src/{n}.o'); s=rng[n][0]
    k=next((x for x in range(0,max(len(t),len(c))) if t[x:x+1]!=c[x:x+1]),None)
    if k is None: rows.append((B[n],n,'same bytes')); continue
    k&=~3
    # owner: functions reading the label at/just before
    tgt=[(a,l) for l,(sc,a) in syms.items() if sc=='.rodata' and s<=a<=s+k]; 
    lab=max(tgt)[1] if tgt else '?'
    own=[f for f,r in ta.items() if any(x[2].split('+')[0]==lab for x in r)]
    st=[f'{f}:{"written" if f in ca else "MISSING"}:{pct[n].get(f,0):.0f}' for f in own]
    cown=sorted({f for f,r in ca.items() for x in r if x[2]==f'.rodata+0x{k:x}'})
    rows.append((B[n],n,f'{s:08X}+{k:x} len {len(t):x}/{len(c):x}',lab,t[k:k+20],c[k:k+20],st[:3],cown[:2]))
for r in sorted(rows,key=lambda r:-r[0]): print(*r)
