# align.py BUNIT LO HI UUNIT [-m]: order-preserving alignment of BFVI functions with a Unite unit's (3-gram similarity + size)
import sys,math,collections,re
sys.path.insert(0,'/dev/shm/cl_link'); import twin,json
u,lo,hi,nu=sys.argv[1:5]; lo,hi=int(lo,16),int(hi,16); u=u if '/' in u else 'game/Unk7F'+u
adr={m[1]:int(m[2],16) for m in re.finditer(r'^(\S+) = \.\w+:0x(\w+);',open(twin.B+'/config/GU6E78/symbols.txt').read(),re.M)}
_,b=twin.parse(f'{twin.B}/build/GU6E78/asm/{u}.s'); _,n=twin.parse(f'{twin.N}/build/GNOE78/asm/{nu}.s')
b=[x for x in b if lo<=adr.get(x[0],lo)<hi]
g=lambda t:collections.Counter(zip(['^']+t+['$'],t+['$']))
B=[g(x[1]) for x in b]; N=[g(x[1]) for x in n]
def sim(a,c,la,lc):
    i=sum(min(v,c[k]) for k,v in a.items()); return 2*i/(sum(a.values())+sum(c.values()))
S=[[sim(B[i],N[j],0,0) for j in range(len(N))] for i in range(len(B))]
I,J=len(B),len(N); D=[[0]*(J+1) for _ in range(I+1)]
for i in range(I-1,-1,-1):
    for j in range(J-1,-1,-1): D[i][j]=max(D[i+1][j],D[i][j+1],D[i+1][j+1]+(S[i][j]-.25))
i=j=0; tot=0
rep={}
for w in json.load(open(twin.B+'/build/GU6E78/report.json'))['units']:
    for f in w.get('functions',[]): rep[f['name']]=f.get('fuzzy_match_percent',0)
while i<I or j<J:
    if i<I and j<J and abs(D[i][j]-(D[i+1][j+1]+S[i][j]-.25))<1e-9 and S[i][j]>.25:
        print(f'{b[i][0][:44]:44} {len(b[i][1])*4:5} {S[i][j]:.2f} {len(n[j][1])*4:5} {n[j][0][:80]}'+(' *' if rep.get(b[i][0],0)>=100 else '')); i+=1;j+=1
    elif i<I and D[i][j]==D[i+1][j]: print(f'{b[i][0][:44]:44} {len(b[i][1])*4:5} ----'+(' *' if rep.get(b[i][0],0)>=100 else '')); i+=1
    else: print(f'{"":44}       ---- {len(n[j][1])*4:5} {n[j][0][:80]}'); j+=1
