# rep.py: unmatched functions ranked by how much of their code is repeated (compressibility of masked opcodes)
import json,re,zlib,subprocess,glob,os
R=json.load(open('build/GU6E78/report.json')); U={}
for u in R['units']:
    for f in u.get('functions',[]):
        if f.get('fuzzy_match_percent',0)<100: U[f['name']]=(u['name'],int(f['size']),f.get('fuzzy_match_percent',0))
out=[]
for p in glob.glob('build/GU6E78/asm/game/*.s'):
    t=open(p).read()
    for m in re.finditer(r'\.fn (\S+?), \w+\n(.*?)\.endfn',t,re.S):
        n=m[1]
        if n not in U or U[n][1]<1200: continue
        ops=re.findall(r'\*/\t(\S+)(.*)',m[2]); 
        s='\n'.join(o+' '+re.sub(r'lbl_\w+|\.L_\w+','L',re.sub(r'\br\d+|\bf\d+','R',a)) for o,a in ops).encode()
        out.append((len(zlib.compress(s,9))/len(ops),U[n],n,len(ops)))
out.sort()
for r,(u,s,pc),n,k in out[:45]: print(f'{r:.2f} {k:5d} insns {pc:5.1f}% {u[-16:]} {n}')
