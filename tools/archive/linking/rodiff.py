# rodiff.py UNIT...: original vs compiled .rodata (words; relocated words as symbol names), aligned diff
import sys,re,struct,subprocess,difflib
A=[a for a in sys.argv[1:]]; sys.argv=['x']; sys.path.insert(0,'/dev/shm/cl_link'); import kit
by={}
for k,x in kit.syms.items(): by.setdefault(x[1],k)
sp=open('config/GU6E78/splits.txt').read()
def show(w):
    if isinstance(w,str): return w
    b=struct.pack('>I',w); f=struct.unpack('>f',b)[0]
    t=''.join(chr(c) if 32<=c<127 else '.' for c in b)
    return f'{w:08x} {t} {f:.6g}' if w else '0'
for n in A:
    if '/' not in n: n='game/Unk7F'+n
    m=re.search(re.escape(n)+r'\.cpp:\n((?:\t.*\n)+)',sp); r=re.search(r'\.rodata\s+start:0x(\S+) end:0x(\S+)',m[1])
    if not r: print(n,'no .rodata range'); continue
    a,b=int(r[1],16),int(r[2],16); d=kit.rd(a,b-a); o=[]
    for i in range(0,len(d)&~3,4):
        w=struct.unpack('>I',d[i:i+4])[0]
        o.append(by.get(w,f'@{w:08X}') if 0x7F004000<=w<0x7F1EB220 or 0x80003100<=w<0x80137000 else w)
    obj=f'build/GU6E78/src/{n}.o'
    OD='build/binutils/powerpc-eabi-objdump'
    t=subprocess.run([OD,'-s','-j','.rodata',obj],capture_output=True,text=True).stdout; c=b''
    for l in t.splitlines():
        q=re.match(r' ([0-9a-f]+) (.{35})',l)
        if q: c+=bytes.fromhex(q[2].replace(' ',''))
    rel=dict((int(x,16),y) for x,y in re.findall(r'^(\S+) R_PPC_ADDR32\s+(\S+)',subprocess.run([OD,'-r','-j','.rodata',obj],capture_output=True,text=True).stdout,re.M))
    cw=[rel.get(i,struct.unpack('>I',c[i:i+4])[0]) for i in range(0,len(c)&~3,4)]
    print(f'== {n} original {len(d):#x} compiled {len(c):#x}')
    for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,o,cw,autojunk=False).get_opcodes():
        if tag=='equal': continue
        print(f'  +{i1*4:x} (0x{a+i1*4:08X}) original: '+' | '.join(map(show,o[i1:i2])[:40] if 0 else [show(x) for x in o[i1:i2]][:40])+f'\n      ours +{j1*4:x}: '+' | '.join([show(x) for x in cw[j1:j2]][:40]))
