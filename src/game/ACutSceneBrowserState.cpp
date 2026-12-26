// ACutSceneBrowserState, the menu that shows the films again.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/ACutSceneBrowserState.h"
#include "game/AMovieState.h"
#include "game/PoolBlocks.h"
#include "game/AApplication.h"
#include "game/AMenuBackground.h"
#include "game/AGUIMenuEntry.h"
#include "game/AGameEventManager.h"
#include "toshi/T2Locale.h"
#include "game/AMusicManager.h"
#include "game/AGUIManager.h"
#include "toshi/T2GUI.h"
#include "game/AGameStateController.h"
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

TCutsceneData *g_pCutsceneData = TNULL;
TTRB *g_pCutsceneTRB = TNULL;

TDEFINE_CLASS(ACutSceneBrowserState, ABaseMenuState, 0x10000, 4);

ACutSceneBrowserState::ACutSceneBrowserState()
{
    m_pList = TNULL;
    m_bButtonHeld = TFALSE;
    m_oMenuInput.AddMapping(AInputMap::ACTION_Confirm, 0, -1.0f);
}

ACutSceneBrowserState::~ACutSceneBrowserState() {}

void ACutSceneBrowserState::LoadData()
{
    TString8 strFile("data/GEMData/Cutscenes.trb");
    g_pCutsceneTRB = new TTRB;
    if (g_pCutsceneTRB->Load(strFile.GetBuffer(), 0) != 0)
        return;
    g_pCutsceneData = (TCutsceneData *)g_pCutsceneTRB->GetSymbolAddress("CutsceneData");
}

void ACutSceneBrowserState::FreeData()
{
    if (g_pCutsceneTRB)
        delete g_pCutsceneTRB;
    g_pCutsceneTRB = TNULL;
    g_pCutsceneData = TNULL;
}

void ACutSceneBrowserState::OnInsertion()
{
    T2Locale *pLocale = T2Locale::ms_pSingleton;
    m_oMenu.AddText(pLocale->GetString(ALocaleString::MENU_Cutscenes), &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pList = m_oMenu.AddList(TNULL, 4, &AGUIManager::ms_pSingleton->m_pData->m_oCutsceneList, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceEntry);

    for (TINT i = 0; i < g_pCutsceneData->m_iCount; i++) {
        TINT iMovie = GetMovie(i);
        if (iMovie != -1) {
            const TCHAR *szLevel;
            if (AGameEventManager::ms_pSingleton->IsBaseCamp(g_pCutsceneData->m_pEntries[iMovie].m_szLevel))
                szLevel = GetLevel(iMovie);
            else
                szLevel = g_pCutsceneData->m_pEntries[iMovie].m_szLevel;
            if (IsLevelDone(szLevel) == 1)
                m_pList->AddValue(pLocale->GetString(iMovie + 0x99), TTRUE);
        }
    }

    m_pList->UpdateLayout();
    m_pList->m_oValues.Choose(0);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

TBOOL ACutSceneBrowserState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (AGameStateController::ms_pSingleton->GetCurrentState() == this) {
        m_oMenuInput.Update(a_fDeltaTime);
        if (m_iNoBack == 0) {
            if (m_oMenuInput.IsJustDown(0) != 0) {
                m_oMenu.PlayBackSound();
                return TTRUE;
            }
        }
        if (m_bButtonHeld == TTRUE) {
            if (m_oMenuInput.IsJustDown(1) == 0)
                m_bButtonHeld = TFALSE;
        }
        TINT iSelected = -1;
        if (!m_bButtonHeld) {
            if (m_oMenuInput.IsJustDown(1) == 1)
                iSelected = m_pList->m_oValues.GetChosen();
        }
        if (iSelected > -1) {
            AMusicManager::ms_pSingleton->QueuePause(1, 0.0f, 0);
            const TCHAR *szMovie = TNULL;
            for (TINT i = 0; i < g_pCutsceneData->m_iCount; i++) {
                TINT iMovie = GetMovie(i);
                if (iMovie != -1) {
                    const TCHAR *szLevel;
                    if (AGameEventManager::ms_pSingleton->IsBaseCamp(g_pCutsceneData->m_pEntries[iMovie].m_szLevel))
                        szLevel = GetLevel(iMovie);
                    else
                        szLevel = g_pCutsceneData->m_pEntries[iMovie].m_szLevel;
                    if (IsLevelDone(szLevel) == 1) {
                        if (--iSelected < 0) {
                            szMovie = g_pCutsceneData->m_pEntries[iMovie].m_szMovie;
                            break;
                        }
                    }
                }
            }
            AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AMovieState(szMovie, 1, 0, TNULL));
        }
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

TBOOL ACutSceneBrowserState::IsLevelDone(const TCHAR *a_szLevel)
{
    AGameEventManager *pLevels = AGameEventManager::ms_pSingleton;
    TString8 strLevel(a_szLevel);
    return pLevels->IsLevelDone(strLevel);
}

void ACutSceneBrowserState::OnDeactivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
    ABaseMenuState::OnDeactivate();
}

void ACutSceneBrowserState::OnRemoval()
{
    g_oTheApp.SetPaused(0);
    ABaseMenuState::OnRemoval();
}

void ACutSceneBrowserState::OnActivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->Show();
    m_bButtonHeld = TTRUE;
    SetRenderMask(g_iRenderMask & ~1);
    AMusicManager::ms_pSingleton->QueuePause(0, 0.0f, 0);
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
