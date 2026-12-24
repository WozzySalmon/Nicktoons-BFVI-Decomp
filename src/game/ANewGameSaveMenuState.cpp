// Unit 0x7F0578C4-0x7F057EDC: ANewGameSaveMenuState, which saves a new game to a slot.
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

TClass *ANewGameSaveMenuState::GetClass() const { return &ms_oClass; }
TObject *ANewGameSaveMenuState::CreateTObject() { return (TObject *)new ANewGameSaveMenuState(); }
TObject *ANewGameSaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANewGameSaveMenuState(); }
void ANewGameSaveMenuState::InitialiseClass() {}
void ANewGameSaveMenuState::DeinitialiseClass() {}
TClass ANewGameSaveMenuState::ms_oClass("ANewGameSaveMenuState", &ABaseMenuState::ms_oClass, ANewGameSaveMenuState::CreateTObject, ANewGameSaveMenuState::CreateTObjectInPlace,
                       ANewGameSaveMenuState::InitialiseClass, ANewGameSaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANewGameSaveMenuState), 4);

ANewGameSaveMenuState::ANewGameSaveMenuState()
    : m_pFile(TNULL), m_iSlot(-1), m_iState(0), m_iResult(0), m_bWasUsed(TFALSE)
{
}

ANewGameSaveMenuState::~ANewGameSaveMenuState() {}

// Puts the current game in the picked slot and copies the settings.
void ANewGameSaveMenuState::CopyGameToSlot()
{
    ASaveSlot &rSlot = m_pFile->m_pData->GetSlot(m_iSlot);
    rSlot.m_iUsed = 1;
    TUtil::MemCopy(&rSlot.m_oGame, g_oTheApp.m_pCurrentGame, sizeof(ASavedGame));
    m_pFile->m_pData->m_oSettings = g_oTheApp.m_pSaveFile->m_pData->m_oSettings;
}

TBOOL ANewGameSaveMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 1: {
        m_iState = 2;
        if (AAutosaveManager::GetSingleton()->WasCardChanged()) {
            CopyGameToSlot();
        } else {
            m_pFile->m_pData->GetSlot(m_iSlot).m_oGame.Reset();
            m_bWasUsed = m_pFile->m_pData->GetSlot(m_iSlot).m_iUsed;
            m_pFile->m_pData->GetSlot(m_iSlot).m_iUsed = 1;
            lbl_801352C8->SaveLevel(0, &m_pFile->m_pData->GetSlot(m_iSlot).m_oGame, 1, 0);
        }
        // The file in memory becomes this one, but keeps its settings.
        AGameSettings oSettings = g_oTheApp.m_pSaveFile->m_pData->m_oSettings;
        g_oTheApp.m_pSaveFile->CopyFrom(m_pFile);
        g_oTheApp.m_pSaveFile->m_pData->m_oSettings = oSettings;
        TUtil::MemCopy(g_oTheApp.m_pCurrentGame, &m_pFile->m_pData->GetSlot(m_iSlot).m_oGame, sizeof(ASavedGame));
        g_oTheApp.SetSlot(m_iSlot);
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

void ANewGameSaveMenuState::OnInsertion()
{
    m_iState = 1;
    m_oMenu.Hide();
    m_oPrompts.Hide();
    ABaseMenuState::OnInsertion();
}

void ANewGameSaveMenuState::OnRemoval()
{
    switch (m_iResult) {
    case 0: {
        m_pFile->m_pData->GetSlot(m_iSlot).m_iUsed = m_bWasUsed;
        ANewGameMenuState *pMenu = new (g_apPoolBlocks[0]) ANewGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Enter(0x1f);
        break;
    }
    case 2: {
        delete m_pFile;
        ANewGameRestartMenuState *pMenu = new (g_apPoolBlocks[0]) ANewGameRestartMenuState();
        pMenu->Enter(0x26);
        break;
    }
    default:
        delete m_pFile;
        if (!AAutosaveManager::GetSingleton()->WasCardChanged())
            lbl_801352C8->DoEvent(TString8("A1L1-001"), 0);
        break;
    }
    m_oMenu.Show();
    m_oPrompts.Show();
    ABaseMenuState::OnRemoval();
}

void ANewGameSaveMenuState::SetSlot(ASaveFile *a_pFile, TINT a_iSlot)
{
    m_pFile = a_pFile;
    m_iSlot = a_iSlot;
}
