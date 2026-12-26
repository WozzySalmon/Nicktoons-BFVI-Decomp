// Unit 0x7F051150-0x7F051490: AOptionsMenuState, the options menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/MainMenuStates.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "game/AAudioSettingsMenuState.h"
#include "game/AControllerHelpMenuState.h"


TClass *AOptionsMenuState::GetClass() const { return &ms_oClass; }
TObject *AOptionsMenuState::CreateTObject() { return (TObject *)new AOptionsMenuState(); }
TObject *AOptionsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AOptionsMenuState(); }
void AOptionsMenuState::InitialiseClass() {}
void AOptionsMenuState::DeinitialiseClass() {}
TClass AOptionsMenuState::ms_oClass("AOptionsMenuState", &ABaseMenuState::ms_oClass, AOptionsMenuState::CreateTObject, AOptionsMenuState::CreateTObjectInPlace,
                       AOptionsMenuState::InitialiseClass, AOptionsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AOptionsMenuState), 4);

AOptionsMenuState::AOptionsMenuState() {}

AOptionsMenuState::~AOptionsMenuState() {}

void AOptionsMenuState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Options);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Audio_Settings);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Controller_Help);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AOptionsMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_AudioSettings: {
        AAudioSettingsMenuState *pMenu = new AAudioSettingsMenuState();
        pMenu->Enter(MENU_AudioSettings);
        break;
    }
    case CHOICE_ControllerHelp: {
        AControllerHelpMenuState *pMenu = new AControllerHelpMenuState();
        pMenu->Enter(MENU_ControllerHelp);
        break;
    }
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
