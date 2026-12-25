# fuzz.py [MIN]: unmatched functions of this game and the most similar MATCHED function of Unite (opcode + call-target n-grams)
import json,re,subprocess,sys,glob,os,collections
import numpy as np
from scipy.sparse import csr_matrix
from concurrent.futures import ThreadPoolExecutor
OD='/root/projects/Nicktoons_BFVI_Decomp/build/binutils/powerpc-eabi-objdump'
def dump(p):
    t=subprocess.run([OD,'-d',p],capture_output=True,text=True).stdout; r={};cur=None
    for l in t.splitlines():
        m=re.match(r'^[0-9a-f]+ <(.+)>:$',l)
        if m: cur=[]; r[m[1]]=cur; continue
        m=re.match(r'^\s+[0-9a-f]+:\t(?:[0-9a-f]{2} ){4}\t(\S+)\s*(.*)',l)
        if m and cur is not None:
            o=m[1]; a=m[2]
            d=re.search(r'(-?\d+)\(r\d+\)',a)
            cur.append(o+(':'+d[1] if d and 'r1)' not in a else ''))
    return r
def load(root,rep,want):
    r=json.load(open(f'{root}/{rep}')); F={}
    jobs=[]
    for u in r['units']:
        n=u['name'].split('/',1)[1] if '/' in u['name'] else u['name']
        fs={f['name']:(int(f['size']),n) for f in u.get('functions',[]) if want(f)}
        if fs:
            b=os.path.dirname(rep)+'/obj/'+n+'.o'
            if os.path.exists(f'{root}/{b}'): jobs.append((f'{root}/{b}',fs))
    with ThreadPoolExecutor(24) as ex:
        for (p,fs),d in zip(jobs,ex.map(lambda j:dump(j[0]),jobs)):
            for k,v in fs.items():
                if k in d and len(d[k])>=MIN: F[k]=(v[1],d[k])
    return F
MIN=int(sys.argv[1]) if len(sys.argv)>1 else 40
A=load('/root/projects/Nicktoons_BFVI_Decomp','build/GU6E78/report.json',lambda f:f.get('fuzzy_match_percent',0)<100)
B=load('/root/projects/Nicktoons_Unite_Decomp','build/GNOE78/report.json',lambda f:f.get('fuzzy_match_percent',0)>=99.99)
print(len(A),len(B))
V={}
def mat(F):
    rows=[];cols=[];data=[];names=list(F)
    for i,k in enumerate(names):
        s=F[k][1]; c=collections.Counter(tuple(s[j:j+3]) for j in range(len(s)-2))
        for g,n in c.items(): rows.append(i);cols.append(V.setdefault(g,len(V)));data.append(n)
    return names,rows,cols,data
na,ra,ca,da=mat(A); nb,rb,cb,db=mat(B); W=len(V)
MA=csr_matrix((np.sqrt(np.array(da,float)),(ra,ca)),(len(na),W)); MB=csr_matrix((np.sqrt(np.array(db,float)),(rb,cb)),(len(nb),W))
df=np.asarray((MA>0).sum(0)).ravel()+np.asarray((MB>0).sum(0)).ravel(); idf=np.log((len(na)+len(nb))/np.maximum(df,1))
from scipy.sparse import diags
MA=MA@diags(idf); MB=MB@diags(idf)
def nrm(M): return diags(1/np.maximum(np.sqrt(np.asarray(M.multiply(M).sum(1)).ravel()),1e-9))@M
S=(nrm(MA)@nrm(MB).T).tocsr(); out=[]
for i,k in enumerate(na):
    r=S.getrow(i)
    if r.nnz==0: continue
    j=r.indices[np.argmax(r.data)]; out.append((r.data.max(),len(A[k][1]),k,A[k][0],nb[j],B[nb[j]][0],len(B[nb[j]][1])))
out.sort(reverse=True)
json.dump([[float(a),*b] for a,*b in out],open('/tmp/fuzz.json','w'))
for o in out[:int(sys.argv[2]) if len(sys.argv)>2 else 80]: print('%.2f %5d %-60s %-22s <- %-70s %s (%d)'%(o[0],o[1],o[2][:60],o[3].replace('game/',''),o[4][:70],o[5].replace('game/',''),o[6]))
