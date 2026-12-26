// Unit 0x7F065688-0x7F065944: AInGameEnableAutosaveState, says that autosave is now on.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/ABaseMenuState.h"
#include "game/InGameMenuStates.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"

TClass *AInGameEnableAutosaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameEnableAutosaveState::CreateTObject() { return (TObject *)new AInGameEnableAutosaveState(); }
TObject *AInGameEnableAutosaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameEnableAutosaveState(); }
void AInGameEnableAutosaveState::InitialiseClass() {}
void AInGameEnableAutosaveState::DeinitialiseClass() {}
TClass AInGameEnableAutosaveState::ms_oClass("AInGameEnableAutosaveState", &ABaseMenuState::ms_oClass, AInGameEnableAutosaveState::CreateTObject, AInGameEnableAutosaveState::CreateTObjectInPlace,
                       AInGameEnableAutosaveState::InitialiseClass, AInGameEnableAutosaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameEnableAutosaveState), 4);

AInGameEnableAutosaveState::AInGameEnableAutosaveState() {}

AInGameEnableAutosaveState::~AInGameEnableAutosaveState() {}

void AInGameEnableAutosaveState::OnInsertion()
{
    AAutosaveManager::GetSingleton()->m_bEnabled = 1;
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Autosave_Enabled);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_OK);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oDefaultText);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AInGameEnableAutosaveState::OnRemoval()
{
    GoBack();
    ABaseMenuState::OnRemoval();
}
