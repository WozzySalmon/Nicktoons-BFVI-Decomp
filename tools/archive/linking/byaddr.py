# byaddr.py UNIT START END: name symbols START<=a<END (all .vmtext, not static init/_GLOBAL_) after /tmp/n_UNIT.o's T symbols, in order
import re,subprocess,sys,collections,glob
u,a0,a1=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16); skip=sys.argv[4:]
p='config/GU6E78/symbols.txt'; s=open(p).read(); old=s
nm=subprocess.run(f"build/binutils/powerpc-eabi-nm -n /tmp/n_{u}.o",shell=True,capture_output=True,text=True).stdout
T=[l.split()[2] for l in nm.splitlines() if len(l.split())==3 and l.split()[1]=='T' and not any(k in l for k in skip)]
A=[(int(m[2],16),m[1]) for m in re.finditer(r'^(\S+) = \.vmtext:0x(\w+);',s,re.M)]
A=[a for a,n in sorted(A) if a0<=a<a1 and not n.startswith(('__static','_GLOBAL'))]
print(len(T),len(A)); assert len(T)==len(A),(T,[hex(a) for a in A])
for a,t in zip(A,T): s=re.sub(r'^\S+ = \.vmtext:0x%X;'%a,'%s = .vmtext:0x%X;'%(t,a),s,flags=re.M)
open(p,'w').write(s)
f=lambda s:{m[2]:m[1] for m in re.finditer(r'^(\S+) = \S+:(0x\w+);',s,re.M)}
o,n=f(old),f(s); ren={o[a]:n[a] for a in o if o[a]!=n[a]}
c=collections.Counter(l.split()[0] for l in s.splitlines() if l); print('dups',[x for x,k in c.items() if k>1 and not x.startswith(('__static','_GLOBAL','gap','_vt.t15T2DynamicVector1ZQ213AAIMoveSolver'))])
for q in glob.glob('src/**/*.cpp',recursive=True)+glob.glob('include/**/*.h',recursive=True):
    x=open(q).read(); y=re.sub(r'__asm__\("([^"]+)"\)',lambda m:'__asm__("%s")'%ren.get(m[1],m[1]),x)
    if x!=y: open(q,'w').write(y); print(q)
