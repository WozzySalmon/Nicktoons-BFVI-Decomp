// Unit 0x7F057594-0x7F0578C4: ANewGameRestartMenuState, shown when a new game could not be saved.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/SaveGameMenuStates.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "game/PoolBlocks.h"


TClass *ANewGameRestartMenuState::GetClass() const { return &ms_oClass; }
TObject *ANewGameRestartMenuState::CreateTObject() { return (TObject *)new ANewGameRestartMenuState(); }
TObject *ANewGameRestartMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANewGameRestartMenuState(); }
void ANewGameRestartMenuState::InitialiseClass() {}
void ANewGameRestartMenuState::DeinitialiseClass() {}
TClass ANewGameRestartMenuState::ms_oClass("ANewGameRestartMenuState", &ABaseMenuState::ms_oClass, ANewGameRestartMenuState::CreateTObject, ANewGameRestartMenuState::CreateTObjectInPlace,
                       ANewGameRestartMenuState::InitialiseClass, ANewGameRestartMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANewGameRestartMenuState), 4);

ANewGameRestartMenuState::ANewGameRestartMenuState() {}

ANewGameRestartMenuState::~ANewGameRestartMenuState() {}

void ANewGameRestartMenuState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_NEW_CHANGED);
    const TWCHAR *pRetry = T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_Retry);
    const TWCHAR *pLeave = T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_Cancel);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    m_oMenu.AddButton(pRetry, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pLeave, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ANewGameRestartMenuState::OnRemoval()
{
    if (m_iChosen == 0) {
        APreNewGameMenuState *pMenu = new (g_apPoolBlocks[0]) APreNewGameMenuState();
        pMenu->Enter(MENU_PreNewGame);
    } else {
        if (!AAutosaveManager::GetSingleton()->WasCardChanged())
            GoBack();
    }
    ABaseMenuState::OnRemoval();
}
