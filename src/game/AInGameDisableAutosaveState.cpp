// Unit 0x7F0653B8-0x7F065688: AInGameDisableAutosaveState, says that autosave is now off.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"


TClass *AInGameDisableAutosaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameDisableAutosaveState::CreateTObject() { return (TObject *)new AInGameDisableAutosaveState(); }
TObject *AInGameDisableAutosaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameDisableAutosaveState(); }
void AInGameDisableAutosaveState::InitialiseClass() {}
void AInGameDisableAutosaveState::DeinitialiseClass() {}
TClass AInGameDisableAutosaveState::ms_oClass("AInGameDisableAutosaveState", &ABaseMenuState::ms_oClass, AInGameDisableAutosaveState::CreateTObject, AInGameDisableAutosaveState::CreateTObjectInPlace,
                       AInGameDisableAutosaveState::InitialiseClass, AInGameDisableAutosaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameDisableAutosaveState), 4);

AInGameDisableAutosaveState::AInGameDisableAutosaveState()
    : m_iGoBackOnLeave(1)
{
}

AInGameDisableAutosaveState::~AInGameDisableAutosaveState() {}

void AInGameDisableAutosaveState::OnInsertion()
{
    AAutosaveManager::GetSingleton()->m_bEnabled = 0;
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Autosave_Disabled);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_OK);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oDefaultText);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AInGameDisableAutosaveState::OnRemoval()
{
    if (m_iGoBackOnLeave)
        GoBack();
    ABaseMenuState::OnRemoval();
}
