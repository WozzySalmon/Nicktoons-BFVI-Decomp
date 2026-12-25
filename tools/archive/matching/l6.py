import sys; sys.path.insert(0,'/dev/shm')
from pat import *
p='src/game/Unk7F08C314.cpp'; S=open(p).read(); F='LoadFromFile__17ATerrainInterfacePCci'
fn=S.index('TTRB *ATerrainInterface::LoadFromFile('); e=S.index('\n}\n',fn); B=S[fn:e]
C='    ATerrainLODBlock::TRBContext oContext; // not used\n'; L='    m_bIsLoaded = TFALSE;\n'; T='ATerrainLODBlock::TRBContext'
ST={'0':'struct P0 { void *m_a; TUINT32 *m_b; };','1':'struct P1 { P1() {} void *m_a; TUINT32 *m_b; };','2':'struct P2 { P2() { m_b = TNULL; } void *m_a; TUINT32 *m_b; };','3':'struct P3 { P3() : m_b(TNULL) {} void *m_a; TUINT32 *m_b; };','4':'struct P4 { P4() { Reset(); } void Reset() { m_b = TNULL; } void *m_a; TUINT32 *m_b; };','5':'struct P5 { P5(TUINT32 *b = TNULL) : m_b(b) {} void *m_a; TUINT32 *m_b; };','6':'struct P6 { P6(TUINT32 *b = TNULL) { m_b = b; } void Set(TUINT32 *b) { m_b = b; } void *m_a; TUINT32 *m_b; };','7':'struct P7 { P7() : m_b(TNULL) {} P7(const P7 &o) : m_a(o.m_a), m_b(o.m_b) {} void *m_a; TUINT32 *m_b; };','8':'struct P8 { P8() : m_b(TNULL) {} P8 &operator=(const P8 &o) { m_a = o.m_a; m_b = o.m_b; return *this; } void *m_a; TUINT32 *m_b; };','9':'struct P9 { P9() : m_b(TNULL) {} ~P9() {} void *m_a; TUINT32 *m_b; };'}
H='\n'.join(ST.values())+'\n'
for k in ST: H+=f'static inline P{k} Mk{k}() {{ P{k} c; c.m_b = TNULL; return c; }}\nstatic inline P{k} Mj{k}() {{ return P{k}(); }}\nstatic inline void St{k}(P{k} *p) {{ p->m_b = TNULL; }}\nstatic inline void Sr{k}(P{k} &p) {{ p.m_b = TNULL; }}\nstatic inline void Bv{k}(P{k} p) {{}}\nstatic inline void Br{k}(const P{k} &p) {{}}\nstatic inline TBOOL Is{k}(const P{k} &p) {{ return p.m_b != TNULL; }}\n'
ctx={}
for k in ST:
    t=f'P{k}'
    ctx[f'd{k}']=f'{t} o;'; ctx[f'a{k}']=f'{t} o; o.m_b = TNULL;'; ctx[f's{k}']=f'{t} o; St{k}(&o);'; ctx[f'r{k}']=f'{t} o; Sr{k}(o);'; ctx[f'm{k}']=f'{t} o = Mk{k}();'; ctx[f'n{k}']=f'{t} o; o = Mk{k}();'; ctx[f'j{k}']=f'{t} o = Mj{k}();'; ctx[f'q{k}']=f'{t} o; o = Mj{k}();'; ctx[f'v{k}']=f'{t} o; Bv{k}(o);'; ctx[f'w{k}']=f'{t} o; Br{k}(o);'; ctx[f'x{k}']=f'{t} o; {t} o2 = o;'; ctx[f'y{k}']=f'{t} o; {t} o2; o2 = o;'; ctx[f'e{k}']=f'{t} o = {t}();'; ctx[f't{k}']=f'{t}();'; ctx[f'u{k}']=f'Bv{k}({t}());'; ctx[f'z{k}']=f'Br{k}({t}());'; ctx[f'i{k}']=f'{t} o; if (Is{k}(o)) {{}}'; ctx[f'p{k}']=f'{t} o; {t} *pO = &o; pO->m_b = TNULL;'; ctx[f'ar{k}']=f'{t} ao[1]; ao[0].m_b = TNULL;'; ctx[f'g{k}']=f'{t} o; {t} &rO = o; rO.m_b = TNULL;'
ctx['b0']='P0 o = { TNULL };'; ctx['b1']='P0 o = { TNULL, TNULL };'; ctx['b2']='P0 o; o.m_a = o.m_a; o.m_b = TNULL;'
V={}
for k,c in ctx.items(): V[k+'_b']=S[:fn]+H+B.replace(C+L,L+'    '+c+'\n')+S[e:]; V[k+'_a']=S[:fn]+H+B.replace(C+L,'    '+c+'\n'+L)+S[e:]
D=dis_all('game/Unk7F08C314.cpp',F,V)
good=[]; 
for k,t in D.items():
    if re.search(r'addi\s+r(\d+),r1,104\b',t) and not re.search(r'stw\s+r\d+,104\(r1\)',t) and re.search(r'stw\s+r\d+,4\(r9\)',t.split('Close__4TTRB')[0][-900:]): good.append((k,len(t.splitlines())-1))
print(len(V),len([1 for t in D.values() if t]),'object right:',good)
z=[k for k,t in D.items() if re.search(r'li\s+r0,0\n(?:.*\n){0,2}.*lwz\s+r11,40\(r9\)',t)]; print('fresh zero in loop 1:',z[:20])
