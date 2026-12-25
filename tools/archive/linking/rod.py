# rod.py LO HI : dump .rodata words/strings with the functions that use them
import sys,re,glob,subprocess
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
import struct
d=open('orig/GU6E78/main_vm.dol','rb').read()
def off(a):
    for i in range(18):
        o,=struct.unpack('>I',d[i*4:i*4+4]); ad,=struct.unpack('>I',d[0x48+i*4:0x4c+i*4]); sz,=struct.unpack('>I',d[0x90+i*4:0x94+i*4])
        if sz and ad<=a<ad+sz: return a-ad+o
use={}
for l in subprocess.run(r"grep -rhoE '^\.fn [^,]+|lbl_8[0-9A-F]{7}@(ha|l|sda21)' build/GU6E78/asm/game/ build/GU6E78/asm/toshi 2>/dev/null",shell=True,capture_output=True,text=True).stdout.split('\n'):
    if l.startswith('.fn '): cur=l[4:]
    elif l.startswith('lbl_'): use.setdefault(int(l[4:12],16),[]).append(cur) if cur not in use.get(int(l[4:12],16),[]) else 0
a=lo
while a<hi:
    b=d[off(a):off(a)+200]; e=b.find(b'\0')
    s=b[:e]
    if e>=2 and all(32<=c<127 or c in(9,10,13) for c in s):
        n=(e+4)&~3; v=repr(s.decode())
    else:
        n=4; w,=struct.unpack('>I',b[:4]); f,=struct.unpack('>f',b[:4]); v=f'{w:08x} {f:.7g}'
    u=use.get(a,[])
    print(f'{a:08X} {v}  {"<- "+", ".join(u[:4])+(" +%d"%(len(u)-4) if len(u)>4 else "") if u else ""}'); a+=n
