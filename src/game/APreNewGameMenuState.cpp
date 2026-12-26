// Unit 0x7F057EDC-0x7F058590: APreNewGameMenuState, which reads the save file before a new game.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TUtil.h"
#include "game/SaveLoad.h"
#include "game/AFrontEndSaveStates.h"
#include "game/SaveGameMenuStates.h"
#include "game/AApplication.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "game/AAutosaveManager.h"
#include "game/AGameStateController.h"
#include "game/PoolBlocks.h"


TClass *APreNewGameMenuState::GetClass() const { return &ms_oClass; }
TObject *APreNewGameMenuState::CreateTObject() { return (TObject *)new APreNewGameMenuState(); }
TObject *APreNewGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APreNewGameMenuState(); }
void APreNewGameMenuState::InitialiseClass() {}
void APreNewGameMenuState::DeinitialiseClass() {}
TClass APreNewGameMenuState::ms_oClass("APreNewGameMenuState", &ABaseMenuState::ms_oClass, APreNewGameMenuState::CreateTObject, APreNewGameMenuState::CreateTObjectInPlace,
                       APreNewGameMenuState::InitialiseClass, APreNewGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(APreNewGameMenuState), 4);

APreNewGameMenuState::APreNewGameMenuState()
    : m_iState(STATE_None), m_pFile(TNULL)
{
}

APreNewGameMenuState::~APreNewGameMenuState() {}

TBOOL APreNewGameMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iState == STATE_Start) {
        m_iState = STATE_Loading;
        AFrontEndNewGameLoad *pLoad = new AFrontEndNewGameLoad(this, m_pFile);
        if (AAutosaveManager::GetSingleton()->WasCardChanged())
            pLoad->StartChangedCardLoad();
        else
            pLoad->StartNewGameLoad();
        AGameStateController::ms_pSingleton->PushState(pLoad);
        return TFALSE;
    }
    return TTRUE;
}

void APreNewGameMenuState::OnResult(TINT a_iResult)
{
    switch (a_iResult) {
    case SaveLoad::RESULT_Done:
        SetState(STATE_Loaded);
        break;
    case SaveLoad::RESULT_NoFile:
        SetState(STATE_NoFile);
        break;
    case SaveLoad::RESULT_CardFormatted:
        SetState(STATE_CardFormatted);
        break;
    case SaveLoad::RESULT_Cancelled:
        SetState(STATE_Cancelled);
        break;
    default:
        SetState(STATE_NoSave);
        break;
    }
}

void APreNewGameMenuState::FreeSaveFile()
{
    delete m_pFile;
    m_pFile = TNULL;
}

void APreNewGameMenuState::SetState(TINT a_iState)
{
    m_iState = a_iState;
}

void APreNewGameMenuState::OnInsertion()
{
    m_iState = STATE_Start;
    m_pFile = new ASaveFile();
    m_oMenu.Hide();
    m_oPrompts.Hide();
    ABaseMenuState::OnInsertion();
}

// Puts the current game in the first slot and copies the settings.
void APreNewGameMenuState::CopyGameToSlot()
{
    g_oTheApp.SetSlot(0);
    ASaveSlot &rSlot = m_pFile->m_pData->GetSlot(0);
    rSlot.m_iUsed = 1;
    TUtil::MemCopy(&rSlot.m_oGame, g_oTheApp.m_pCurrentGame, sizeof(ASavedGame));
    m_pFile->m_pData->m_oSettings = g_oTheApp.m_pSaveFile->m_pData->m_oSettings;
}

void APreNewGameMenuState::OnRemoval()
{
    switch (m_iState) {
    case STATE_Loaded: {
        ANewGameMenuState *pMenu = new (g_apPoolBlocks[0]) ANewGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Enter(MENU_NewGame);
        break;
    }
    case STATE_NoFile: {
        if (AAutosaveManager::GetSingleton()->WasCardChanged())
            CopyGameToSlot();
        AConfirmCreateSaveGameMenuState *pMenu = new (g_apPoolBlocks[0]) AConfirmCreateSaveGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Enter(MENU_ConfirmCreateSaveGame);
        break;
    }
    case STATE_CardFormatted: {
        if (AAutosaveManager::GetSingleton()->WasCardChanged())
            CopyGameToSlot();
        ACreateSaveGameMenuState *pMenu = new (g_apPoolBlocks[0]) ACreateSaveGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Enter(MENU_CreateSaveGame);
        break;
    }
    case STATE_NoSave:
        FreeSaveFile();
        if (!AAutosaveManager::GetSingleton()->WasCardChanged()) {
            g_oTheApp.SetSlot(0);
            g_oTheApp.m_pCurrentGame->Reset();
            ASaveSlot &rSlot = g_oTheApp.m_pSaveFile->m_pData->GetSlot(0);
            rSlot.m_oGame.Reset();
            rSlot.m_iUsed = 1;
            AGameEventManager::ms_pSingleton->DoEvent(TString8("A1L1-001"), 0);
        }
        break;
    case STATE_Cancelled:
        FreeSaveFile();
        if (!AAutosaveManager::GetSingleton()->WasCardChanged())
            GoBack();
        break;
    }
    m_oMenu.Show();
    m_oPrompts.Show();
    ABaseMenuState::OnRemoval();
}
