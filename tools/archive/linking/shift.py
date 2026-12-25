# shift.py: symbols of the linked ELF that aren't at their address, and the first differing bytes of vmtext.bin
import re,subprocess
S={}
for l in open('config/GU6E78/symbols.txt'):
    m=re.match(r'^(\S+) = \.(\w+):0x([0-9A-F]+)',l)
    if m: S[m[1]]=(int(m[3],16),m[2])
o=subprocess.run(['build/binutils/powerpc-eabi-nm','-n','build/GU6E78/main_vm.elf'],capture_output=True,text=True).stdout
bad=[]
for l in o.splitlines():
    p=l.split()
    if len(p)==3 and p[2] in S and S[p[2]][0]!=int(p[0],16) and not p[2].startswith(('__static_init','_GLOBAL_')): bad.append((S[p[2]][0],hex(int(p[0],16)),p[2]))
bad.sort(); print(len(bad),'moved')
for b in bad[:12]: print(hex(b[0]),*b[1:])
a=open('build/GU6E78/vmtext.bin','rb').read(); b=open('orig/GU6E78/files/vmtext.bin','rb').read()
d=[i for i in range(min(len(a),len(b))) if a[i]!=b[i]]; print(len(a),len(b),len(d),'bytes differ',[hex(0x7F004000+i) for i in d[:10]])
