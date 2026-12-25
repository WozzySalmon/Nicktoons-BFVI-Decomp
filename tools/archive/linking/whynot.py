import sys,json,re,subprocess,collections
from concurrent.futures import ThreadPoolExecutor
bl=json.load(open('/tmp/cl_B.json'))
items=[i for i in bl['items'] if i.get('group')=='B']
OD='build/binutils/powerpc-eabi-objdump'
syms={}
for l in open('config/GU6E78/symbols.txt'):
    m=re.match(r'(\S+) = (\S+):0x([0-9A-F]+);.*?(?:size:0x([0-9A-F]+))?',l)
    if m: syms[m[1]]=(m[2],int(m[3],16))
def load(p):
    t=subprocess.run([OD,'-dr','--no-show-raw-insn','-j','.text','-j','.vmtext',p],capture_output=True,text=True).stdout
    f={};cur=None
    for l in t.splitlines():
        m=re.match(r'([0-9a-f]+) <(.+)>:$',l)
        if m: cur=f.setdefault(m[2],[]);base=int(m[1],16);continue
        m=re.match(r'\s+([0-9a-f]+):\s+(R_PPC\S+)\s+(\S+)',l)
        if m and cur is not None: cur.append((int(m[1],16)-base,m[2],m[3]))
    h=subprocess.run([OD,'-h',p],capture_output=True,text=True).stdout
    return f,re.findall(r'\d+ (\.\S+)\s+([0-9a-f]{8})',h)
def dump(p,sec):
    return subprocess.run([OD,'-s','-j',sec,p],capture_output=True,text=True).stdout
units=sorted({i['unit'] for i in items})
def u(n): return n,load(f'build/GU6E78/obj/{n}.o'),load(f'build/GU6E78/src/{n}.o')
D={}
with ThreadPoolExecutor(20) as ex:
    for n,a,b in ex.map(u,units): D[n]=(a,b)
kinds=collections.defaultdict(list)
for i in items:
    (ta,ts),(ca,cs)=D[i['unit']]
    t=ta.get(i['name']) ; c=ca.get(i['name'])
    if t is None or c is None:
        k='noname'; ex=[]
    else:
        ex=[]
        k=set()
        def norm(l): return {(o&~3,'LO' in ty,'HA' in ty):r for o,ty,r in l if not (r.startswith('.vmtext') or r.startswith('.text'))}
        T,C=norm(t),norm(c)
        for o in sorted(set(T)|set(C)):
            x,y=T.get(o),C.get(o)
            if x==y or x is None: continue
            tb=x.split('+')[0]; 
            sec=syms.get(tb,('?',))[0]
            if y is None:
                if sec=='.vmtext' or sec=='?': continue
                k.add(sec+'->none'); ex.append((x,y)); continue
            if sec=='.vmtext' and re.match('fn_',tb): k.add('call'); ex.append((x,y)); continue
            cb=y.split('+')[0]
            ck=cb if cb.startswith('.') else ('lbl' if re.match(r'(lbl|fn)_',cb) else 'name')
            k.add(f'{sec}:{"lbl" if re.match("(lbl|fn|jump)_",tb) else "name"}->{ck}')
            ex.append((x,y))
        k=' '.join(sorted(k)) or 'none'
    kinds[k].append((i['size'],i['unit'],i['name'],list(dict.fromkeys(ex))[:4]))
for k,v in sorted(kinds.items(),key=lambda x:-sum(y[0] for y in x[1])):
    print(f'## {k}: {len(v)} fns {sum(y[0] for y in v)} B')
    for x in sorted(v,key=lambda y:-y[0])[:int(sys.argv[1]) if len(sys.argv)>1 else 3]: print('   ',*x)
