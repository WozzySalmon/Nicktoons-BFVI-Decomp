import sys; sys.path.insert(0,'/dev/shm')
from sw import *
p='src/game/Unk7F08C314.cpp'; S=open(p).read(); F='LoadFromFile__17ATerrainInterfacePCci'
fn=S.index('TTRB *ATerrainInterface::LoadFromFile('); e=S.index('\n}\n',fn); B=S[fn:e]
C='    ATerrainLODBlock::TRBContext oContext; // not used\n'; L='    m_bIsLoaded = TFALSE;\n'; T='ATerrainLODBlock::TRBContext'
H=f'''static inline void ByV({T} c) {{}}
static inline void ByR(const {T} &c) {{}}
static inline void Loc() {{ {T} c; }}
static inline void LocN(TBOOL &b) {{ {T} c; b = TFALSE; }}
static inline void LocM(TBOOL &b) {{ b = TFALSE; {T} c; }}
static inline void ClV(TTRB &t, {T} c) {{ t.Close(); }}
static inline void ClL(TTRB &t) {{ {T} c; t.Close(); }}
static inline void LdL(TTRB &t, const TCHAR *s) {{ {T} c; t.Close(); t.Load(s, 0); }}
static inline {T} Mk() {{ return {T}(); }}

'''
ctx={'now':C,'none':'','tmp':f'    {T}();\n','byv':f'    ByV({T}());\n','byr':f'    ByR({T}());\n','loc':'    Loc();\n','blk':f'    {{\n        {T} oContext;\n    }}\n','mk':'    Mk();\n','mkv':f'    {T} oContext = Mk();\n','eq':f'    {T} oContext = {T}();\n','byl':f'    {T} oContext;\n    ByV(oContext);\n','new':f'    new (alloca(8)) {T}();\n','arr':f'    {T} aoContexts[1];\n'}
V={}
for k,c in ctx.items():
    V[k+'_a']=B.replace(C+L,c+L); V[k+'_b']=B.replace(C+L,L+c)
V['locn']=B.replace(C+L,'    LocN(m_bIsLoaded);\n'); V['locm']=B.replace(C+L,'    LocM(m_bIsLoaded);\n')
cl='    m_oVISTRB.Close();\n    m_oVISTRB.Load(a_szPath, 0);\n'; assert cl in B
V['clv']=B.replace(C,'').replace('    m_oVISTRB.Close();\n',f'    ClV(m_oVISTRB, {T}());\n'); V['cll']=B.replace(C,'').replace('    m_oVISTRB.Close();\n','    ClL(m_oVISTRB);\n'); V['ldl']=B.replace(C,'').replace(cl,'    LdL(m_oVISTRB, a_szPath);\n')
# wrapped to the end of a block, or the whole rest in a block
rest=B[B.index(L)+len(L):]
V['scope']=B.replace(C+L+rest,C+L+'    {\n'+rest+'\n    }')
for k in list(V):
    b=V[k]; n=[-1]
    V[k+'_i']=b.replace('    m_iPreviousGroup = -1;\n','    TINT i;\n    m_iPreviousGroup = -1;\n',1).replace('for (TINT i = 0','for (i = 0')
V={k:S[:fn]+H+v+S[e:] for k,v in V.items()}
r=sweep(p,F,V,14)
def show(t,n=60):
    open('src/game/zz_h.cpp','w').write(t); x=subprocess.run(['tools/fncmp.py','src/game/zz_h.cpp',F,F],capture_output=True,text=True).stdout.splitlines(); os.remove('src/game/zz_h.cpp')
    b=[i for i,l in enumerate(x) if l[:2] in('!!','~~','@@')]; print(x[-1]); print('\n'.join(l[:104] for l in x[max(0,b[0]-8):b[-1]+4][:n]))
show(V['now_b'],96)
