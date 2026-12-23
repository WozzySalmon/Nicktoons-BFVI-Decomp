// ACutSceneBrowserState, the menu that shows the films again.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/ACutSceneBrowserState.h"
#include "game/AMovieState.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F06ListItem.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk801350BC.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80135760.h"
#include "game/TUnkStateMgr.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

// data/GEMData/Cutscenes.trb
struct TCutsceneData {
    struct Entry {
        const TCHAR *m_szMovie;
        const TCHAR *m_szLevel; // the level it belongs to
    };

    TINT m_iCount;
    Entry *m_pEntries;
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TCutsceneData *lbl_801351D0 __asm__("lbl_801351D0");
extern TTRB *lbl_801351D4 __asm__("lbl_801351D4");

TDEFINE_CLASS(ACutSceneBrowserState, ABaseMenuState, 0x10000, 4);

ACutSceneBrowserState::ACutSceneBrowserState()
{
    m_pList = TNULL;
    m_bButtonHeld = TFALSE;
    m_oUnk15A0.Unk7F00976C(1, 0, -1.0f);
}

ACutSceneBrowserState::~ACutSceneBrowserState() {}

void ACutSceneBrowserState::LoadData()
{
    TString8 strFile("data/GEMData/Cutscenes.trb");
    lbl_801351D4 = new TTRB;
    if (lbl_801351D4->Load(strFile.GetBuffer(), 0) != 0)
        return;
    lbl_801351D0 = (TCutsceneData *)lbl_801351D4->GetSymbolAddress("CutsceneData");
}

void ACutSceneBrowserState::FreeData()
{
    if (lbl_801351D4)
        delete lbl_801351D4;
    lbl_801351D4 = TNULL;
    lbl_801351D0 = TNULL;
}

void ACutSceneBrowserState::OnInsertion()
{
    TUnk7F18EC00 *pLocale = lbl_80135774;
    m_oUnk2C.Unk7F06BA6C(pLocale->Unk7F18ECE0(0x98), lbl_80135224->m_pUnk58->m_aUnk34);
    m_pList = m_oUnk2C.fn_7F06BC10(0, 4, lbl_80135224->m_pUnk58->m_aUnk2A4, lbl_80135224->m_pUnk58->m_aUnk33C);

    for (TINT i = 0; i < lbl_801351D0->m_iCount; i++) {
        TINT iMovie = GetMovie(i);
        if (iMovie != -1) {
            const TCHAR *szLevel;
            if (lbl_801352C8->fn_7F08A194(lbl_801351D0->m_pEntries[iMovie].m_szLevel))
                szLevel = GetLevel(iMovie);
            else
                szLevel = lbl_801351D0->m_pEntries[iMovie].m_szLevel;
            if (IsLevelDone(szLevel) == 1)
                m_pList->Unk7F06F2A0(pLocale->Unk7F18ECE0(iMovie + 0x99), TTRUE);
        }
    }

    m_pList->Unk7F06F2C4();
    m_pList->m_oUnk4BC.Unk7F06B25C(0);
    m_oUnk2C.Unk7F06C580(lbl_80135224->m_pUnk58->m_aUnk374, lbl_80135224->m_pUnk58->m_aUnk3EC, lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

TBOOL ACutSceneBrowserState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (lbl_801351C8->Unk7F04640C() == this) {
        m_oUnk15A0.Unk7F008E50(a_fDeltaTime);
        if (m_iUnk15C0 == 0) {
            if (m_oUnk15A0.Unk7F0097D0(0) != 0) {
                m_oUnk2C.Unk7F06C534();
                return TTRUE;
            }
        }
        if (m_bButtonHeld == TTRUE) {
            if (m_oUnk15A0.Unk7F0097D0(1) == 0)
                m_bButtonHeld = TFALSE;
        }
        TINT iSelected = -1;
        if (!m_bButtonHeld) {
            if (m_oUnk15A0.Unk7F0097D0(1) == 1)
                iSelected = m_pList->GetCurrent();
        }
        if (iSelected > -1) {
            TUnk801350BC::ms_pSingleton->Unk7F0121C8(1, 0.0f, 0);
            const TCHAR *szMovie = TNULL;
            for (TINT i = 0; i < lbl_801351D0->m_iCount; i++) {
                TINT iMovie = GetMovie(i);
                if (iMovie != -1) {
                    const TCHAR *szLevel;
                    if (lbl_801352C8->fn_7F08A194(lbl_801351D0->m_pEntries[iMovie].m_szLevel))
                        szLevel = GetLevel(iMovie);
                    else
                        szLevel = lbl_801351D0->m_pEntries[iMovie].m_szLevel;
                    if (IsLevelDone(szLevel) == 1) {
                        if (--iSelected < 0) {
                            szMovie = lbl_801351D0->m_pEntries[iMovie].m_szMovie;
                            break;
                        }
                    }
                }
            }
            lbl_801351C8->fn_7F0460C0(new (g_apPoolBlocks[0]) AMovieState(szMovie, 1, 0, TNULL));
        }
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

TBOOL ACutSceneBrowserState::IsLevelDone(const TCHAR *a_szLevel)
{
    TUnk7F086C1C *pLevels = lbl_801352C8;
    TString8 strLevel(a_szLevel);
    return pLevels->IsLevelDone(strLevel);
}

void ACutSceneBrowserState::OnDeactivate()
{
    lbl_801351E8->Unk7F050E54();
    ABaseMenuState::OnDeactivate();
}

void ACutSceneBrowserState::OnRemoval()
{
    lbl_800AD55C.Unk7F004CA0(0);
    ABaseMenuState::OnRemoval();
}

void ACutSceneBrowserState::OnActivate()
{
    lbl_801351E8->Unk7F050EAC();
    m_bButtonHeld = TTRUE;
    Unk7F18C6E4(lbl_80135764 & ~1);
    TUnk801350BC::ms_pSingleton->Unk7F0121C8(0, 0.0f, 0);
    ABaseMenuState::OnActivate();
}

TINT ACutSceneBrowserState::GetMovie(TINT a_iLine)
{
    switch (a_iLine) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 27;
    case 6: return 5;
    case 7: return 6;
    case 8: return 28;
    case 9: return 7;
    case 10: return 8;
    case 11: return 29;
    case 12: return 9;
    case 13: return 10;
    case 14: return 11;
    case 15: return 30;
    case 16: return 12;
    case 17: return 13;
    case 18: return 31;
    case 19: return 14;
    case 20: return 15;
    case 21: return 32;
    case 22: return 16;
    case 23: return -1;
    case 24: return -1;
    case 25: return 17;
    case 26: return 18;
    case 27: return 19;
    case 28: return 33;
    case 29: return 20;
    case 30: return 21;
    case 31: return 22;
    case 32: return 25;
    case 33: return 26;
    default: return -1;
    }
}

const TCHAR *ACutSceneBrowserState::GetLevel(TINT a_iMovie)
{
    switch (a_iMovie) {
    case 27: return "A1L3";
    case 28: return "A1L4";
    case 29: return "A1L5";
    case 30: return "A2L1";
    case 31: return "A2L2";
    case 32: return "A2L4";
    case 33: return "A3L2";
    }
    return TNULL;
}
