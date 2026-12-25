# twin.py: nearest Unite function for every unmatched function (opcode 3-gram cosine, idf weighted) -> /tmp/twin.json
import re,glob,json,math,collections,sys
import numpy as np
from concurrent.futures import ProcessPoolExecutor
B='/root/projects/Nicktoons_BFVI_Decomp'; N='/root/projects/Nicktoons_Unite_Decomp'
def parse(p):
    out=[]; cur=None
    for l in open(p):
        if l.startswith('.fn '): cur=[l[4:].split(',')[0],[]]; continue
        if l.startswith('.endfn'):
            if cur: out.append(cur)
            cur=None; continue
        if cur and l.startswith('/* '):
            x=l.split('*/',1)[1].split('/*')[0].strip()
            op,_,a=x.partition('\t') if '\t' in x else x.partition(' ')
            imm=''
            if op in('li','cmpwi','cmplwi','addi','lwz','stw','lfs','stfs','lbz','stb','lha','lhz','sth','ori','andi.','rlwinm','mulli'):
                m=re.findall(r'(?<![\w@])(-?0x[0-9a-f]+)',a)
                if m and '@' not in a and '(r1)' not in a: imm=m[-1]
            cur[1].append(op+imm if imm else op)
    return p,out
def load(root,gid):
    fs=glob.glob(f'{root}/build/{gid}/asm/game/*.s')+glob.glob(f'{root}/build/{gid}/asm/toshi/*.s'); r=[]
    with ProcessPoolExecutor(20) as ex:
        for p,o in ex.map(parse,fs,chunksize=4):
            u=p.split('/asm/')[1][:-2]
            r+=[(u,n,t) for n,t in o]
    return r
if __name__=='__main__':
    b=load(B,'GU6E78'); n=load(N,'GNOE78'); print(len(b),len(n))
    def st(root,gid):
        d={}
        for u in json.load(open(f'{root}/build/{gid}/report.json'))['units']:
            for f in u.get('functions',[]): d[(u['name'].split('main_vm/')[-1].split('main/')[-1],f['name'])]=f.get('fuzzy_match_percent',0)
        return d
    sb,sn=st(B,'GU6E78'),st(N,'GNOE78')
    b=[x for x in b if sb.get((x[0],x[1]),0)<100 and len(x[2])>=14]; n=[x for x in n if len(x[2])>=12]; print(len(b),len(n))
    def grams(t):
        t=['^']+t+['$']; return collections.Counter(zip(t,t[1:],t[2:]))
    gn=[grams(x[2]) for x in n]; df=collections.Counter(k for g in gn for k in g)
    idf=lambda k:math.log((len(gn)+1)/(df.get(k,0)+1))+0.3
    inv=collections.defaultdict(list); norm=np.zeros(len(gn))
    for i,g in enumerate(gn):
        w={k:math.sqrt(c)*idf(k) for k,c in g.items()}; s=math.sqrt(sum(v*v for v in w.values())); norm[i]=s
        for k,v in w.items(): inv[k].append((i,v/s))
    inv={k:(np.array([i for i,_ in v]),np.array([x for _,x in v])) for k,v in inv.items()}
    out=[]; LN=np.array([len(x[2]) for x in n],float)
    for u,f,t in b:
        g=grams(t); w={k:math.sqrt(c)*idf(k) for k,c in g.items()}; s=math.sqrt(sum(v*v for v in w.values()))
        sc=np.zeros(len(gn))
        for k,v in w.items():
            if k in inv: ii,vv=inv[k]; sc[ii]+=vv*v/s
        L=len(t); sc=sc*np.minimum(LN,L)/np.maximum(LN,L)**0.999; j=int(sc.argmax()); out.append((u,f,len(t)*4,round(float(sc[j]),3),n[j][0],n[j][1],len(n[j][2])*4,sn.get((n[j][0],n[j][1]),0)))
    json.dump(out,open('/tmp/twin.json','w'))
    for lo in(.95,.9,.8,.7,.6):
        S=[x for x in out if x[3]>=lo]; print(lo,len(S),sum(x[2] for x in S),'unite matched:',sum(x[2] for x in S if x[7]>=100))
