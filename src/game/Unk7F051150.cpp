// Unit 0x7F051150-0x7F051490: AOptionsMenuState, the options menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/MainMenuStates.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"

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
    const void *pTitle = T2Locale::ms_pSingleton->GetString(28);
    const void *pText1 = T2Locale::ms_pSingleton->GetString(31);
    const void *pText2 = T2Locale::ms_pSingleton->GetString(539);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.Unk7F06B9DC(pText1, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText2, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AOptionsMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        AAudioSettingsMenuState *pMenu = new AAudioSettingsMenuState();
        pMenu->Unk7F050CE4(0xF);
        break;
    }
    case 1: {
        AControllerHelpMenuState *pMenu = new AControllerHelpMenuState();
        pMenu->Unk7F050CE4(0x10);
        break;
    }
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
