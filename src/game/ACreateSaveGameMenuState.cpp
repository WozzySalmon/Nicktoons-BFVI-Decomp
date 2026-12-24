// Unit 0x7F0567F4-0x7F056D40: ACreateSaveGameMenuState, which makes a new save file.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TUtil.h"
#include "game/AFrontEndSaveStates.h"
#include "game/SaveGameMenuStates.h"
#include "game/AApplication.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "game/AAutosaveManager.h"
#include "game/AGameStateController.h"
#include "game/PoolBlocks.h"

extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");

TClass *ACreateSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ACreateSaveGameMenuState::CreateTObject() { return (TObject *)new ACreateSaveGameMenuState(); }
TObject *ACreateSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACreateSaveGameMenuState(); }
void ACreateSaveGameMenuState::InitialiseClass() {}
void ACreateSaveGameMenuState::DeinitialiseClass() {}
TClass ACreateSaveGameMenuState::ms_oClass("ACreateSaveGameMenuState", &ABaseMenuState::ms_oClass, ACreateSaveGameMenuState::CreateTObject, ACreateSaveGameMenuState::CreateTObjectInPlace,
                       ACreateSaveGameMenuState::InitialiseClass, ACreateSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACreateSaveGameMenuState), 4);

ACreateSaveGameMenuState::ACreateSaveGameMenuState()
    : m_pFile(TNULL), m_iState(0), m_iResult(0)
{
}

ACreateSaveGameMenuState::~ACreateSaveGameMenuState()
{
    delete m_pFile;
}

TBOOL ACreateSaveGameMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 1: {
        m_iState = 2;
        StartNewGame();
        FreeSaveFile();
        AFrontEndNewGameSave *pSave = new AFrontEndNewGameSave(&m_iResult, g_oTheApp.m_pSaveFile);
        pSave->StartNewGameSave();
        AGameStateController::ms_pSingleton->PushState(pSave);
        break;
    }
    case 2:
        return TTRUE;
    }
    return TFALSE;
}

// Starts a new game in the first slot.
void ACreateSaveGameMenuState::StartNewGame()
{
    ASaveSlot &rSlot = m_pFile->m_pData->GetSlot(0);
    rSlot.m_oGame.Reset();
    rSlot.m_iUsed = 1;
    lbl_801352C8->SaveLevel(0, &rSlot.m_oGame, 1, 0);
    // The file in memory becomes this one, but keeps its settings.
    AGameSettings oSettings = g_oTheApp.m_pSaveFile->m_pData->m_oSettings;
    g_oTheApp.m_pSaveFile->CopyFrom(m_pFile);
    g_oTheApp.m_pSaveFile->m_pData->m_oSettings = oSettings;
    TUtil::MemCopy(g_oTheApp.m_pCurrentGame, &rSlot.m_oGame, sizeof(ASavedGame));
    g_oTheApp.SetSlot(0);
}

void ACreateSaveGameMenuState::FreeSaveFile()
{
    delete m_pFile;
    m_pFile = TNULL;
}

void ACreateSaveGameMenuState::OnInsertion()
{
    m_iState = 1;
    m_oMenu.Hide();
    m_oPrompts.Hide();
    ABaseMenuState::OnInsertion();
}

void ACreateSaveGameMenuState::OnRemoval()
{
    switch (m_iResult) {
    case 0:
        if (!AAutosaveManager::GetSingleton()->WasCardChanged())
            GoBack();
        break;
    case 2: {
        ANewGameRestartMenuState *pMenu = new (g_apPoolBlocks[0]) ANewGameRestartMenuState();
        pMenu->Enter(0x26);
        break;
    }
    default:
        if (!AAutosaveManager::GetSingleton()->WasCardChanged())
            lbl_801352C8->DoEvent(TString8("A1L1-001"), 0);
        break;
    }
    m_oMenu.Show();
    m_oPrompts.Show();
    ABaseMenuState::OnRemoval();
}

void ACreateSaveGameMenuState::SetFile(ASaveFile *a_pFile)
{
    m_pFile = a_pFile;
}
