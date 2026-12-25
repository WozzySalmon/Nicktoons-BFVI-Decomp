# cuts.py UNIT [-a]: functions of a unit in order with the rodata file blocks they read; runs folded unless -a
import re,struct,sys,bisect
u=sys.argv[1]; u=u if '/' in u else 'game/Unk7F'+u
d=open('orig/GU6E78/main_vm.dol','rb').read(); sec=[]
for i in range(18):
    o,=struct.unpack('>I',d[i*4:i*4+4]); ad,=struct.unpack('>I',d[0x48+i*4:0x4c+i*4]); sz,=struct.unpack('>I',d[0x90+i*4:0x94+i*4])
    if sz: sec.append((o,ad,sz))
def off(a):
    for o,ad,sz in sec:
        if ad<=a<ad+sz: return a-ad+o
R0,R1=0x80042C60,0x8007C140; o=off(R0); blob=d[o:o+R1-R0]
bl=[R0+m.start() for m in re.finditer(rb'bad_alloc\0',blob) if m.start()%4==0]
addr={m[1]:int(m[2],16) for m in re.finditer(r'^(\S+) = \.\w+:0x(\w+);',open('config/GU6E78/symbols.txt').read(),re.M)}
t=open(f'build/GU6E78/asm/{u}.s').read()
def blk(v): return bisect.bisect_right(bl,v)-1
last=None; run=[]
def flush():
    if run: print(f'   {run[0][0]:08X}-{run[-1][0]+run[-1][1]:08X} {len(run)} fns: '+', '.join(r[2] for r in (run if len(run)<4 else run[:2]+run[-1:])))
import json
for m in re.finditer(r'^\.fn (\S+), (\w+)\n((?:.*\n)*?)\.endfn',t,re.M):
    a=re.search(r'/\* (\w{8}) ',m[3]); 
    if not a: continue
    a=int(a[1],16); n=len(re.findall(r'^/\* \w{8} ',m[3],re.M))*4
    s=set()
    for h in re.findall(r'\b([\w.$]+)@(?:ha|l|sda21)',m[3]):
        v=addr.get(h)
        if v and R0<=v<R1: s.add(blk(v))
    st='init' if 'static_init' in m[1] else 'I/D' if m[1].startswith('_GLOBAL_') else ''
    if s or st or '-a' in sys.argv:
        flush(); run=[]
        print(f'{a:08X} {n:5} {sorted(s)} {st} {m[1][:70]}')
    else: run.append((a,n,m[1][:40]))
flush()
used=re.search(re.escape(u)+r'\.cpp:\n((?:\t.*\n)+)',open('config/GU6E78/splits.txt').read())[1]; print(used)
