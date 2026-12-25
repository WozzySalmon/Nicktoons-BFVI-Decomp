# rouse.py UNIT [LO HI]: each original .rodata word with the functions that read it
import sys,re,struct
a=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,'/dev/shm/cl_link'); import kit
n=a[0] if '/' in a[0] else 'game/Unk7F'+a[0]
m=re.search(re.escape(n)+r'\.cpp:\n((?:\t.*\n)+)',open('config/GU6E78/splits.txt').read())[1]; r=re.search(r'\.rodata\s+start:0x(\S+) end:0x(\S+)',m)
lo,hi=(int(a[1],16),int(a[2],16)) if len(a)>2 else (int(r[1],16),int(r[2],16))
A=kit.asm(n); use={}
for f,l in A.items():
    for x in set(re.findall(r'; (\S+?)(?:\+0x[0-9a-f]+)?(?: =|$)','\n'.join(l),re.M)):
        if x in kit.syms and lo<=kit.syms[x][1]<hi: use.setdefault(kit.syms[x][1],[]).append(f[:34])
z=False
for i in range(lo,hi,4):
    d=kit.rd(i,4); u=use.get(i)
    if d==b'\0\0\0\0' and not u and z: continue
    z=d==b'\0\0\0\0' and not u
    v=struct.unpack('>I',d)[0]; s=''.join(chr(c) if 32<=c<127 else '.' for c in d)
    print(f'{i:08X} {v:08x} {s} {struct.unpack(">f",d)[0]:.5g}',u or '')
