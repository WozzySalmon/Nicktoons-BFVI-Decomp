// Unit 0x7F065944-0x7F065C84: AChangedMemCardConfirmSaveMenuState, asks before saving when the memory card has changed.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/SaveGameMenuStates.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "game/PoolBlocks.h"


TClass *AChangedMemCardConfirmSaveMenuState::GetClass() const { return &ms_oClass; }
TObject *AChangedMemCardConfirmSaveMenuState::CreateTObject() { return (TObject *)new AChangedMemCardConfirmSaveMenuState(); }
TObject *AChangedMemCardConfirmSaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AChangedMemCardConfirmSaveMenuState(); }
void AChangedMemCardConfirmSaveMenuState::InitialiseClass() {}
void AChangedMemCardConfirmSaveMenuState::DeinitialiseClass() {}
TClass AChangedMemCardConfirmSaveMenuState::ms_oClass("AChangedMemCardConfirmSaveMenuState", &ABaseMenuState::ms_oClass, AChangedMemCardConfirmSaveMenuState::CreateTObject, AChangedMemCardConfirmSaveMenuState::CreateTObjectInPlace,
                       AChangedMemCardConfirmSaveMenuState::InitialiseClass, AChangedMemCardConfirmSaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AChangedMemCardConfirmSaveMenuState), 4);

AChangedMemCardConfirmSaveMenuState::AChangedMemCardConfirmSaveMenuState() {}

AChangedMemCardConfirmSaveMenuState::~AChangedMemCardConfirmSaveMenuState() {}

void AChangedMemCardConfirmSaveMenuState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_CHANGED);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Yes);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_No);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AChangedMemCardConfirmSaveMenuState::OnRemoval()
{
    if (m_iChosen == CHOICE_Yes) {
        APreNewGameMenuState *pMenu = new (g_apPoolBlocks[0]) APreNewGameMenuState();
        pMenu->Enter(MENU_PreNewGame);
    } else {
        AInGameDisableAutosaveState *pMenu = new (g_apPoolBlocks[0]) AInGameDisableAutosaveState();
        if (AAutosaveManager::GetSingleton()->m_iCardChanged == 2)
            pMenu->m_iGoBackOnLeave = 0;
        pMenu->Enter(MENU_DisableAutosave);
    }
    ABaseMenuState::OnRemoval();
}
