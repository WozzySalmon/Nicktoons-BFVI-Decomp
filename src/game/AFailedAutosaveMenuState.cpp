// Unit 0x7F04D05C-0x7F04D3CC: AFailedAutosaveMenuState, shown when an autosave failed.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/SaveLoad.h"
#include "game/ALocaleString.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/AAutosaveManager.h"
#include "game/SaveGameMenuStates.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"
#include "game/PoolBlocks.h"
#include "game/ASyncAutosaveState.h"


TClass *AFailedAutosaveMenuState::GetClass() const { return &ms_oClass; }
TObject *AFailedAutosaveMenuState::CreateTObject() { return (TObject *)new AFailedAutosaveMenuState(); }
TObject *AFailedAutosaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFailedAutosaveMenuState(); }
void AFailedAutosaveMenuState::InitialiseClass() {}
void AFailedAutosaveMenuState::DeinitialiseClass() {}
TClass AFailedAutosaveMenuState::ms_oClass("AFailedAutosaveMenuState", &ABaseMenuState::ms_oClass, AFailedAutosaveMenuState::CreateTObject, AFailedAutosaveMenuState::CreateTObjectInPlace,
                       AFailedAutosaveMenuState::InitialiseClass, AFailedAutosaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AFailedAutosaveMenuState), 4);

AFailedAutosaveMenuState::AFailedAutosaveMenuState() {}

AFailedAutosaveMenuState::~AFailedAutosaveMenuState() {}

void AFailedAutosaveMenuState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_AutosaveFailed);
    const TWCHAR *pRetry = T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_Retry);
    const TWCHAR *pOff = T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_ContinueWOSaving);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    m_oMenu.AddButton(pRetry, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pOff, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AFailedAutosaveMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_Retry: {
        ASyncAutosaveState *pState = new ASyncAutosaveState();
        pState->StartHeaderSave();
        AGameStateController::ms_pSingleton->PushState((AGameState *)pState);
        break;
    }
    case CHOICE_ContinueWithoutSaving: {
        AAutosaveManager::GetSingleton()->OnSaveFinished(SaveLoad::RESULT_Cancelled);
        AInGameDisableAutosaveState *pMenu = new (g_apPoolBlocks[0]) AInGameDisableAutosaveState();
        pMenu->Enter(MENU_DisableAutosave);
        break;
    }
    default:
        AAutosaveManager::GetSingleton()->OnSaveFinished(SaveLoad::RESULT_Cancelled);
        break;
    }
    ABaseMenuState::OnRemoval();
}
