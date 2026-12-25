# pair.py UNIT [--apply]: names for a unit's functions from its built object: in-order alignment on identical masked instructions
import sys,re,subprocess,collections
u=sys.argv[1]; u=u if '/' in u else 'game/Unk7F'+u
D='build/binutils/powerpc-eabi-objdump'
def fns(o):
    t=subprocess.run([D,'-dr',o],capture_output=True,text=True).stdout; r=[];cur=None
    for l in t.splitlines():
        m=re.match(r'^([0-9a-f]+) <(.+)>:$',l)
        if m: cur=[m[2],[],int(m[1],16)]; r.append(cur); continue
        m=re.match(r'^\s+([0-9a-f]+):\t((?:[0-9a-f]{2} ){4})\s',l)
        if m and cur: cur[1].append(int(m[2].replace(' ',''),16)); continue
        m=re.match(r'^\s+([0-9a-f]+): (R_PPC\S+)\s+(\S+)',l)
        if m and cur:
            i=(int(m[1],16)-cur[2])//4
            if 0<=i<len(cur[1]):
                w=cur[1][i]; cur[1][i]=(w&0xfc000003) if 'REL24' in m[2] else (w&0xffff0000 if 'SDA21' not in m[2] and 'EMB' not in m[2] else w&0xffe00000)
    return r
def norm(r): # drop internal relocs: branches are already pc-relative
    def b(w):
        o=w>>26
        return w&0xfc000003 if o==18 else w&0xffff0003 if o==16 else w
    return [(n,tuple(map(b,c))) for n,c,_ in r if c]
A=norm(fns(f'build/GU6E78/obj/{u}.o')); o=[a[2:] for a in sys.argv if a.startswith('o=')]; B=norm(fns(o[0] if o else f'build/GU6E78/src/{u}.o'))
B=[b for b in B if not b[0].startswith('.')]
I,J=len(A),len(B); L=[[0]*(J+1) for _ in range(I+1)]
for i in range(I-1,-1,-1):
    for j in range(J-1,-1,-1):
        same=A[i][1]==B[j][1]
        L[i][j]=max(L[i+1][j],L[i][j+1],L[i+1][j+1]+(len(A[i][1])+(20 if A[i][0]==B[j][0] else 0) if same else -1))
i=j=0; P=[]
while i<I and j<J:
    if A[i][1]==B[j][1] and L[i][j]==L[i+1][j+1]+len(A[i][1])+(20 if A[i][0]==B[j][0] else 0): P.append((A[i][0],B[j][0])); i+=1;j+=1
    elif L[i][j]==L[i+1][j]: i+=1
    else: j+=1
S=open('config/GU6E78/symbols.txt').read()
todo=[(a,b) for a,b in P if a!=b and not re.match(r'(_GLOBAL_|__static_init)',b)]
for a,b in todo:
    if re.search('^'+re.escape(b)+' =',S,re.M): print('EXISTS',a,b); continue
    print(a,'->',b)
    if '--apply' in sys.argv: print(subprocess.run(['python3','tools/rename.py',a,b],capture_output=True,text=True).stdout.strip()[-100:])
print(len(P),'paired of',I,'original,',J,'ours')
