s+='''
def base(b,where,share,first):
    b=b.replace('            TCHAR szName[64];\\n','')
    top='    TCHAR szName[64];\\n'; c='    '+T+' oContext;\\n'
    b=b.replace(C+L,{0:top+L+c,1:L+top+c,2:top+c+L,3:L+c}[where])
    if where==3: b=b.replace('    TTRB *pCollisionTRB = TNULL;\\n','    TTRB *pCollisionTRB = TNULL;\\n'+top,1)
    n=[-1]
    if share:
        def f(m): n[0]+=1; return 'for (i = 0' if share>>n[0]&1 else m[0]
        b=re.sub(r'for \\(TINT i = 0',f,b); b=b.replace('    TTRB *pCollisionTRB = TNULL;\\n','    TINT i'+(' = 0' if first else '')+';\\n    TTRB *pCollisionTRB = TNULL;\\n',1)
    return b
V={}
for w in range(4):
    for sh in range(8):
        for f in ((0,1) if sh else (0,)): V[f'w{w}s{sh}f{f}']=S[:fn]+H+base(B,w,sh,f)+S[e:]
r=sweep(p,F,V,12)
def show(t,n=60):
    open('src/game/zz_h.cpp','w').write(t); x=subprocess.run(['tools/fncmp.py','src/game/zz_h.cpp',F,F],capture_output=True,text=True).stdout.splitlines(); os.remove('src/game/zz_h.cpp')
    b=[i for i,l in enumerate(x) if l[:2] in('!!','~~','@@')]; print(x[-1])
    if b: print('\\n'.join(l[:104] for l in x[max(0,b[0]-8):b[-1]+4][:n]))
show(V[r[0][1]],40)
'''
open('/dev/shm/l5b.py','w').write(s)
