# ad2.py UNIT SYM TARGET [SRC] [-n N]: opcode-aligned diff (ignores registers and stack offsets) of a compiled function and the original
import subprocess,sys,re,difflib,os
os.chdir('/root/projects/Nicktoons_BFVI_Decomp')
u,sym,tgt=sys.argv[1:4]; src=sys.argv[4] if len(sys.argv)>4 else f'src/game/Unk7F{u}.cpp'
e='SN_NGC_PATH=build/compilers/ProDG/3.7 TMP=/dev/shm TEMP=/dev/shm TMPDIR=/dev/shm'
if os.path.exists('/dev/shm/cl_link/ad2.o'): os.remove('/dev/shm/cl_link/ad2.o')
subprocess.run(f'python3 tools/prodg_cc.py -- env {e} build/tools/wibo build/compilers/ProDG/3.7/ngccc.exe -O2 -fno-weak -frepo -fno-implicit-inline-templates -Iinclude -Ibuild/GU6E78/include -DBUILD_VERSION=0 -DVERSION_GU6E78 -c {src} -o /dev/shm/cl_link/ad2.o 2>&1 | grep -E "cpp:[0-9]+:|h:[0-9]+:" | grep -v warning | head -12',shell=True)
def f(o,n):
    t=subprocess.run(['build/binutils/powerpc-eabi-objdump','-dr',o],capture_output=True,text=True).stdout
    r=[];on=False
    for l in t.splitlines():
        m=re.match(r'^[0-9a-f]+ <(.+)>:$',l)
        if m: on=m[1]==n; continue
        if not on: continue
        m=re.match(r'^\s+([0-9a-f]+):\t(?:[0-9a-f]{2} ){4}\t?(.*)',l)
        if m: r.append([m[1],m[2].replace('\t',' ').strip()])
        elif 'R_PPC' in l and r: r[-1][1]+='  <'+l.split()[-1]+'>'
    return r
if not os.path.exists('/dev/shm/cl_link/ad2.o'): sys.exit('no object')
A=f('/dev/shm/cl_link/ad2.o',sym); B=f(f'build/GU6E78/obj/game/Unk7F{u}.o',tgt)
def n(x):
    x=x.split('  <')[0]; op=x.split()[0]; r=x[len(op):]
    if op[0]=='b' or op=='bl': return op
    r=re.sub(r'\b[rf]\d+','R',r); r=re.sub(r'-?\d+\(R\)','M',r)
    return op+r
a=[n(x[1]) for x in A]; b=[n(x[1]) for x in B]
print(len(a),len(b))
for t,i,j,k,m in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
    if t=='equal': print(f'   = {j-i}   (ours {A[i][0]}, orig {B[k][0]})'); continue
    for x in A[i:j]: print('  -',x[1][:80])
    for x in B[k:m]: print('  +',x[1][:80])
