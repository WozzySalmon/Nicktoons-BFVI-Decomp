// Unit 0x7F051150-0x7F051490: AOptionsMenuState, the options menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/MainMenuStates.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"

class AAudioSettingsMenuState : public ABaseMenuState {
public:
    AAudioSettingsMenuState() __asm__("__23AAudioSettingsMenuState");
    TUINT8 m_aUnkPad[0x34];
};

class AControllerHelpMenuState : public ABaseMenuState {
public:
    AControllerHelpMenuState() __asm__("__24AControllerHelpMenuState");
    TUINT8 m_aUnkPad[0x214];
};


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
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(28);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(31);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(539);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AOptionsMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case 0: {
        AAudioSettingsMenuState *pMenu = new AAudioSettingsMenuState();
        pMenu->Enter(0xF);
        break;
    }
    case 1: {
        AControllerHelpMenuState *pMenu = new AControllerHelpMenuState();
        pMenu->Enter(0x10);
        break;
    }
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
