import re,sys,json,subprocess
sys.path.insert(0,'tools')
from pathlib import Path
import splitunit as S
R=Path('src/game')
def rd(n): return (R/f'Unk7F{n}.cpp').read_text()
def wr(n,s): (R/f'Unk7F{n}.cpp').write_text(s.rstrip()+'\n')
def rep(s,a,b,c=1):
    assert s.count(a)>=1,a; return s.replace(a,b,c)
COCO='    const TCHAR *Unk7F11E8DC() { return "ALL_coconuke.trb"; } // its string is in every file with this class\n'
# projectiles
s=rd('159554'); s=rep(s,'    static TClass ms_oClass;\n\n    TUINT8 m_aUnk4[0x29c];','    static TClass ms_oClass;\n\n'+COCO+'\n    TUINT8 m_aUnk4[0x29c];')
s=rep(s,'    void Unk7F159668(TObject *a_pOwner, TFLOAT a_fUnk);\n','    void Unk7F159668(TObject *a_pOwner, TFLOAT a_fUnk);\n    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left\n')
s=s.rstrip()+'\n\nTFLOAT AProjectileRipZipper::UnkStripped() { return -1.0f; }\n'; wr('159554',s)
s=rd('15BB6C'); s=rep(s,'    virtual void UnkSlot39();\n};\n\nclass TUnk7F0C4B38Result','    virtual void UnkSlot39();\n\n'+COCO+'};\n\nclass TUnk7F0C4B38Result')
s=rep(s,'    void Unk7F15BCAC(TFLOAT a_fValue);\n','    void Unk7F15BCAC(TFLOAT a_fValue);\n    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left\n')
s=s.rstrip()+'\n\nTFLOAT AProjectileVortexOozeBall::UnkStripped() { return -1.0f; }\n'; wr('15BB6C',s)
# artist menu
s=rd('05517C'); s=rep(s,'#include <new>\n','#include <new>\n#include "toshi/TRenderName.h"\n'); wr('05517C',s)
# base schedules
s=rd('15FFE8')
s=re.sub(r'(extern const TScheduleTask lbl_\w+\[\] __asm__\("lbl_\w+"\);\n)+\n*','''// Each schedule's tasks: the task's number and its time (-1: no limit).
static const TScheduleTask s_aIdle[] = { { 13, 0.3f } };
static const TScheduleTask s_aFidget[] = { { 15, -1.0f } };
static const TScheduleTask s_aPatrol[] = { { 0, 0.0f }, { 4, 2.0f }, { 13, 2.3f } };
static const TScheduleTask s_aRecoil[] = { { 5, 0.0f }, { 6, -1.0f }, { 7, 0.5f } };
static const TScheduleTask s_aAttack[] = { { 10, 0.0f }, { 8, -1.0f }, { 9, 0.05f }, { 11, -1.0f }, { 12, -1.0f } };
static const TScheduleTask s_aBlock[] = { { 5, 0.0f }, { 16, -1.0f } };
static const TScheduleTask s_aGotoLeader[] = { { 1, -1.0f } };
static const TScheduleTask s_aGotoGoal[] = { { 4, 2.5f } };
static const TScheduleTask s_aFlee[] = { { 2, 3.0f }, { 12, 0.5f } };
static const TScheduleTask s_aDeath[] = { { 5, 0.0f }, { 17, -1.0f } };

''',s)
for a,b in (('80136C88','Idle'),('80136C90','Fidget'),('80072154','Patrol'),('8007216C','Recoil'),('80072184','Attack'),('800721AC','Block'),('80136C98','GotoLeader'),('80136CA0','GotoGoal'),('800721BC','Flee'),('800721CC','Death')): s=rep(s,f'lbl_{a}',f's_a{b}')
wr('15FFE8',s)
# sprite shader HAL: definitions in the original's order
s=rd('0366B4'); s=rep(s,'    virtual void StartFlush();\n    virtual void EndFlush();\n','    virtual void StartFlush() {}\n    virtual void EndFlush() {}\n')
s=rep(s,'void ASpriteShaderHAL::StartFlush() {}\nvoid ASpriteShaderHAL::EndFlush() {}\n','')
lines=s.split('\n'); st=next(i for i,l in enumerate(lines) if l.startswith('TClass *ASpriteShaderHAL::GetClass'))
addr={}
for a,n in S.original_functions('game/Unk7F0366B4'): addr.setdefault(S.class_key(n),a)
fix,fn=[],[]
for c in S.chunks(lines,st):
    t='\n'.join(lines[c['s']-1:c['e']]).strip('\n'); m=re.search(r'(\w+::~?\w+)\(',c['head'].split('ms_oClass(')[0])
    k=m and m[1]
    if 'ms_oClass(' in c['head'] or k is None or re.search(r'::(GetClass|CreateTObject|CreateTObjectInPlace|InitialiseClass|DeinitialiseClass)$',k): fix.append(t)
    else:
        assert k in addr,k; fn.append((addr[k],t))
fn.sort(); out=[]
body='\n'.join(lines[:st]).rstrip()+'\n\n'
for i,t in enumerate(fix):
    body+=t+('\n\n' if 'sizeof(' in t else '\n')
for i,(a,t) in enumerate(fn):
    one='\n' not in t; nxt=i+1<len(fn) and '\n' not in fn[i+1][1]
    body+=t+('\n' if one and nxt else '\n\n')
wr('0366B4',body)
