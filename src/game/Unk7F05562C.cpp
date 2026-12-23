// Unit 0x7F05562C-0x7F055C9C: ABonus1MenuState, the first bonus level menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/AApplication.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk80135224.h"

class ABonus1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonus1MenuState();
    virtual ~ABonus1MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TClass *ABonus1MenuState::GetClass() const { return &ms_oClass; }
TObject *ABonus1MenuState::CreateTObject() { return (TObject *)new ABonus1MenuState(); }
TObject *ABonus1MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABonus1MenuState(); }
void ABonus1MenuState::InitialiseClass() {}
void ABonus1MenuState::DeinitialiseClass() {}
TClass ABonus1MenuState::ms_oClass("ABonus1MenuState", &ABaseMenuState::ms_oClass, ABonus1MenuState::CreateTObject, ABonus1MenuState::CreateTObjectInPlace,
                       ABonus1MenuState::InitialiseClass, ABonus1MenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABonus1MenuState), 4);

ABonus1MenuState::ABonus1MenuState() {}

ABonus1MenuState::~ABonus1MenuState() {}

void ABonus1MenuState::OnInsertion()
{
    m_oUnk2C.AddText(TS16_LITERAL("\000B\000o\000n\000u\000s\000 \000S\000e\000l\000e\000c\000t\000i\000o\000n\000 \000A\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0001\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0002\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0003\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0004\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0005\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0006\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ABonus1MenuState::OnRemoval()
{
    if (m_iUnk159C != -1)
        g_oTheApp.m_pUnk28->m_pUnkC->GetSlot(g_oTheApp.m_iIndex).m_iUnk0 = 1;
    switch (m_iUnk159C) {
    case 0:
        lbl_801352C8->SetRequiredDone(TString8("HUB3"));
        lbl_801352C8->SetRequiredDone(TString8("BON1"));
        lbl_801352C8->DoEvent(TString8("BON1-001"), 0);
        break;
    case 1:
        lbl_801352C8->SetRequiredDone(TString8("HUB3"));
        lbl_801352C8->SetRequiredDone(TString8("BON2"));
        lbl_801352C8->DoEvent(TString8("BON2-001"), 0);
        break;
    case 2:
        lbl_801352C8->SetRequiredDone(TString8("HUB3"));
        lbl_801352C8->SetRequiredDone(TString8("BON3"));
        lbl_801352C8->DoEvent(TString8("BON3-001"), 0);
        break;
    case 3:
        lbl_801352C8->SetRequiredDone(TString8("HUB3"));
        lbl_801352C8->SetRequiredDone(TString8("BON4"));
        lbl_801352C8->DoEvent(TString8("BON4-001"), 0);
        break;
    case 4:
        lbl_801352C8->SetRequiredDone(TString8("HUB3"));
        lbl_801352C8->SetRequiredDone(TString8("BON5"));
        lbl_801352C8->DoEvent(TString8("BON5-001"), 0);
        break;
    case 5:
        lbl_801352C8->SetRequiredDone(TString8("HUB3"));
        lbl_801352C8->SetRequiredDone(TString8("BON6"));
        lbl_801352C8->DoEvent(TString8("BON6-001"), 0);
        break;
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
