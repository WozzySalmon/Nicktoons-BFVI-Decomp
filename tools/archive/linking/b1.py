import sys; sys.path.insert(0,'/dev/shm/cl_link/gen')
from menu import *
HD='''#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
'''
EXT={'T':'extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");\n','S':'extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");\n',
'M':'extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");\n','H':'extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");\n',
'G':'extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");\n','D':'extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");\n',
'I':'extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");\n','A':'extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");\n'}
INC={'T':['TUnk7F18EC00'],'S':['TUnk80135224'],'M':['TUnkStateMgr'],'H':[],'G':['TUnk7F086C1C'],'D':['TUnk7F004000','TUnk7F004000Array','TUnk7F004000Data'],'I':['TUnk80135098'],'A':['TUnk801350BC']}
def unit(addr,end,c,what,ext,cls,body,extrainc='',pre='',hd=HD):
    t=f'// Unit 0x{addr}-0x{end}: {c}, {what}.\n'+hd+extrainc+'#include "game/ABaseMenuState.h"\n'
    t+=''.join(f'#include "game/{i}.h"\n' for i in sorted(sum((INC[e] for e in ext),[])))
    t+='\n'+pre+f'class {c} : public ABaseMenuState {{\n    TDECLARE_CLASS();\n\npublic:\n    {c}();\n    virtual ~{c}();\n\n{cls}}};\n\n'
    t+=''.join(EXT[e] for e in ext)+'\n'+reg(c)+body
    open(f'src/game/Unk{addr}.cpp','w').write(t)
OI='    virtual void OnInsertion();\n'; OR='    virtual void OnRemoval();\n'; OA='    virtual void OnActivate();\n'
CD=lambda c,b='': f'\n{c}::{c}()\n{{\n{b}}}\n\n{c}::~{c}() {{}}\n' if b else f'\n{c}::{c}() {{}}\n\n{c}::~{c}() {{}}\n'
ACT=lambda c: f'\nvoid {c}::OnActivate()\n{{\n    ABaseMenuState::OnActivate();\n    Unk7F044FA8(0, 7, 0.0f, 0.0f);\n}}\n'
SEL='''    if (m_iUnk159C != -1)
        lbl_800AD55C.m_pArray->m_pData->At(lbl_800AD55C.m_iIndex).m_iUnk00 = 1;
'''
c='ANoUsedSlotsMenuState'
unit('7F058C0C','7F058E1C',c,"the menu shown when no save slot is used",'TS',OI+OR+OA,CD(c,'    m_iUnk15C0 = 1;\n')+
 ins(c,f'    const void *pTitle = {loc(474)};\n    const void *pBack = {loc(100)};\n'+title('pTitle','4C')+item('pBack')+finish())+ACT(c)+
 f'\nvoid {c}::OnRemoval()\n{{\n    Unk7F044DEC();\n    ABaseMenuState::OnRemoval();\n}}\n')
c='ABonusLevelObjectiveMenuState'
unit('7F059958','7F059C64',c,"a bonus level's objective screen",'TS',OI+OR+OA+'\n    ABaseMenuState *m_pUnk15CC; // 0x15CC: the state to enter after this one\n    TINT m_iUnk15D0;            // 0x15D0: its number\n',
 CD(c,'    m_pUnk15CC = TNULL;\n    m_iUnk15D0 = -1;\n')+
 ins(c,title(loc(127),'4C')+item(loc(128))+finish())+ACT(c)+
 f'\nvoid {c}::OnRemoval()\n{{\n    ABaseMenuState::OnRemoval();\n    if (m_pUnk15CC)\n        m_pUnk15CC->Unk7F050CE4(m_iUnk15D0);\n}}\n')
S8='#include "toshi/TString8.h"\n'
def lv(a,b,first=False,ind='        '): return f'{ind}lbl_801352C8->Unk7F08{"B2A8" if first else "B1D4"}(TString8("{a}"));\n{ind}lbl_801352C8->Unk7F0894AC(TString8("{b}"), 0);\n'
c='ABonus2MenuState'
unit('7F055C9C','7F055FDC',c,"the second bonus level menu",'SDG',OI+OR,CD(c)+
 ins(c,title(w('Bonus Selection B'))+item(w('Bonus9'))+finish())+
 f'\nvoid {c}::OnRemoval()\n{{\n{SEL}    switch (m_iUnk159C) {{\n    case 0:\n{lv("BON9","BON9-001")}        break;\n    default:\n        Unk7F044DEC();\n        break;\n    }}\n    ABaseMenuState::OnRemoval();\n}}\n',S8)
c='ASaveGameMenuState'
LL='        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) ALoadLevelState("Level1"));\n        break;\n'
unit('7F05185C','7F051BD0' if 0 else '7F051D5C',c,"the save slot menu",'SMH',OI+OR,CD(c)+
 ins(c,title(w('Save Game'))+item(w('Slot 1'))+item(w('Slot 2'))+item(w('Slot 3'))+finish())+
 f'\nvoid {c}::OnRemoval()\n{{\n    switch (m_iUnk159C) {{\n    case 0:\n    case 1:\n{LL}    case 2:\n{LL}    }}\n    ABaseMenuState::OnRemoval();\n}}\n','#include "game/ALoadLevelState.h"\n')
c='AInGameMenuState'
unit('7F04E7C0','7F04EAB4',c,"an in-game test menu",'SMI',OI+OR,CD(c)+
 ins(c,title(w('In Game Menu'))+item(w('Main Menu'))+item(w('Do Nothing2'))+item(w('Do Nothing3'))+finish())+
 f'\nvoid {c}::OnRemoval()\n{{\n    lbl_80135098->Unk7F00A374(2);\n    ABaseMenuState::OnRemoval();\n    if (m_iUnk159C == 0)\n        lbl_801351C8->Unk7F046234();\n}}\n')
def act(addr,end,c,n,t,items,cases,fn,idn):
    b=CD(c)+ins(c,title(w(t))+''.join(item(w(i)) for i in items)+finish())
    b+=f'\nvoid {c}::OnRemoval()\n{{\n    TBOOL bLeft = TFALSE;\n{SEL}    switch (m_iUnk159C) {{\n'
    for i,(x,y) in enumerate(cases): b+=f'    case {i}:\n        bLeft = Unk{fn}();\n{lv(x,y,i==0)}        break;\n'
    b+='    default:\n        Unk7F044DEC();\n        break;\n    }\n    if (!bLeft)\n        ABaseMenuState::OnRemoval();\n}\n'
    b+=f'\n// Leaves this menu and the state below it when it was opened as state {idn:#x}.\nTBOOL {c}::Unk{fn}()\n{{\n    TBOOL bLeft = TFALSE;\n    if (Unk7F045174() == {idn:#x}) {{\n        bLeft = TTRUE;\n        ABaseMenuState::OnRemoval();\n        lbl_801351C8->Unk7F046234();\n    }}\n    return bLeft;\n}}\n'
    unit(addr,end,c,f"the level menu of act {n}",'SDGM',OI+OR+f'\n    TBOOL Unk{fn}();\n',b,S8)
act('7F054CCC','7F05517C','AAct3MenuState',3,'Act 3',['A03H01: Hub','A03L02: Volcanic Ascent','A03L03: Boss Vortex'],[('A2L4','HUB3-001'),('A3L2','A3L2-001'),('A3L3','A3L3-001')],'7F055028',0x19)
act('7F0547A8','7F054CCC','AAct2MenuState',2,'Act 2',['A02H01: Hub','A02L01: RuinForest','A02L02: VegTown','A02L04: BossCabbage'],[('A1L5','HUB2-001'),('A2L1','A2L1-001'),('A2L2','A2L2-001'),('A2L4','A2L4-001')],'7F054B78',0x18)
act('7F0541A0','7F0547A8','AAct1MenuState',1,'Act 1',['A01H01: Hub','A01L01: Sandbar','A01L02: CliffShip','A01L03: ShoreSurvivor','A01L04: CrabTown','A01L05: BossCarapace'],[('A1L2','HUB1-001')]+[(f'A1L{i}',f'A1L{i}-001') for i in range(1,6)],'7F054654',0x17)
c='ABonus1MenuState'
b=CD(c)+ins(c,title(w('Bonus Selection A'))+''.join(item(w(f'Bonus{i}')) for i in range(1,7))+finish())
b+=f'\nvoid {c}::OnRemoval()\n{{\n{SEL}    switch (m_iUnk159C) {{\n'
for i in range(6): b+=f'    case {i}:\n        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));\n{lv(f"BON{i+1}",f"BON{i+1}-001")}        break;\n'
b+='    default:\n        Unk7F044DEC();\n        break;\n    }\n    ABaseMenuState::OnRemoval();\n}\n'
unit('7F05562C','7F055C9C',c,"the first bonus level menu",'SDG',OI+OR,b,S8)
c='ATestLevelSelectState'
b=CD(c)+ins(c,title(w('Test Level State'))+''.join(item(w(i)) for i in ['Old Test Level',"01 - Trev's","02 - Ollie's","03 - H's","04 - Blake's","05 - Anthony's"])+finish())
b+=f'\nvoid {c}::OnRemoval()\n{{\n    switch (m_iUnk159C) {{\n'
for i in range(6): b+=f'    case {i}:\n        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) ALoadLevelState("{"Testlevel0%d"%i if i else "Level1"}"));\n        break;\n'
b+='    default:\n        Unk7F044DEC();\n        break;\n    }\n    ABaseMenuState::OnRemoval();\n}\n'
unit('7F05228C','7F0526EC',c,"the test level menu",'SMH',OI+OR,b,'#include "game/ALoadLevelState.h"\n')
c='AVideoMenuState'
b='''
// The movies in the menu's order.
static const TCHAR *s_aszMovies[] = MOVIES;
'''
b+=CD(c)+ins(c,'    TUnk7F18EC00 *pTexts = lbl_80135774;\n'+''.join(f'    const void *p{n} = pTexts->Unk7F18ECE0({i:#x});\n' for n,i in [('Title',33),('Text1',73),('Text2',74),('Text3',75),('Text4',76)])+title('pTitle')+''.join(item(f'pText{i}') for i in range(1,5))+finish())
b+=f'''
void {c}::OnRemoval()
{{
    switch (m_iUnk159C) {{
    case 0:
    case 1:
    case 2:
    case 3: {{
        TCHAR *szName = m_szUnk15CC;
        lbl_801350BC->Unk7F0121C8(1, 0, 0.0f);
        AVideoMenuState *pMenu = new (lbl_801361A0) AVideoMenuState();
        pMenu->m_iUnk15C8 = 0x12;
        TString8 strName(s_aszMovies[m_iUnk159C]);
        TStringManager::String8Copy(szName, strName.m_pBuffer, sizeof(m_szUnk15CC));
        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) AMovieState(szName, 1, 0, pMenu));
        break;
    }}
    default:
        Unk7F044DEC();
        break;
    }}
    ABaseMenuState::OnRemoval();
}}

void {c}::OnActivate()
{{
    ABaseMenuState::OnActivate();
    lbl_801350BC->Unk7F0121C8(0, 0, 0.0f);
}}
'''
sys.path.insert(0,'/dev/shm/cl_link'); sys.argv=['x']; import kit,struct
t=struct.unpack('>4I',kit.rd(0x8007C390,16)); names=[kit.rd(a,40).split(b'\0')[0].decode() for a in t]; print(names, hex(kit.rd(0x8004CC0C,8)[0]), kit.rd(0x8004CC0C,8))
b=b.replace('MOVIES','{ '+', '.join(f'"{n}"' for n in names)+' }')
unit('7F053D5C','7F0541A0',c,"the video menu",'TSMHA',OI+OR+OA+'\n    TCHAR m_szUnk15CC[0x40]; // 0x15CC: the name of the movie to play\n',b,S8+'#include "game/AMovieState.h"\n')
