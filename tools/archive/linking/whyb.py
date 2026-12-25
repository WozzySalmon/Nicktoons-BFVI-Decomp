# whyb.py: for each group B function, the relocation names that differ (original -> ours)
import json,re,subprocess,collections,sys
from concurrent.futures import ThreadPoolExecutor
J=json.load(open('/tmp/bl.json')); B=[x for x in J['items'] if x['group']=='B']
D='build/binutils/powerpc-eabi-objdump'
names=dict(re.findall(r'^(\S+) = \.\w+:0x(\w+);',open('config/GU6E78/symbols.txt').read(),re.M))
def fns(o):
    t=subprocess.run([D,'-dr','--no-show-raw-insn',o],capture_output=True,text=True).stdout
    r={};cur=None
    for l in t.splitlines():
        m=re.match(r'^([0-9a-f]+) <(.+)>:$',l)
        if m: cur=m[2]; base=int(m[1],16); r[cur]=[]; continue
        m=re.match(r'^\s+([0-9a-f]+): (R_PPC\S+)\s+(\S+)',l)
        if m and cur: r[cur].append((int(m[1],16)-base,m[2],m[3]))
    return r
units=sorted({b['unit'] for b in B})
def one(u): return u,fns(f'build/GU6E78/obj/{u}.o'),fns(f'build/GU6E78/src/{u}.o')
data={}
with ThreadPoolExecutor(20) as ex:
    for u,a,b in ex.map(one,units): data[u]=(a,b)
pairs=collections.defaultdict(set); why=collections.Counter(); sz=collections.Counter()
out=[]
for x in B:
    a,b=data[x['unit']]; n=x['name']
    if n not in a: out.append((x,'no orig')); continue
    if n not in b: out.append((x,'not found in ours')); continue
    A,Bb=a[n],b[n]; d=[]
    if len(A)!=len(Bb): d.append(('nrel',len(A),len(Bb)))
    for (o,t,s),(o2,t2,s2) in zip(A,Bb):
        if s!=s2: d.append((s,s2)); 
    out.append((x,sorted(set(d)) or 'same'))
json.dump([(x['unit'],x['name'],x['size'],w) for x,w in out],open('/tmp/whyb.json','w'))
for x,w in sorted(out,key=lambda z:-z[0]['size'])[:int(sys.argv[1]) if len(sys.argv)>1 else 40]: print(x['size'],x['unit'],x['name'],x['why'],w if isinstance(w,str) else w[:4])
