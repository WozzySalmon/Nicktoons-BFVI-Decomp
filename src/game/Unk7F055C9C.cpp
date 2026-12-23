// Unit 0x7F055C9C-0x7F055FDC: ABonus2MenuState, the second bonus level menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk80135224.h"

class ABonus2MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonus2MenuState();
    virtual ~ABonus2MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TClass *ABonus2MenuState::GetClass() const { return &ms_oClass; }
TObject *ABonus2MenuState::CreateTObject() { return (TObject *)new ABonus2MenuState(); }
TObject *ABonus2MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABonus2MenuState(); }
void ABonus2MenuState::InitialiseClass() {}
void ABonus2MenuState::DeinitialiseClass() {}
TClass ABonus2MenuState::ms_oClass("ABonus2MenuState", &ABaseMenuState::ms_oClass, ABonus2MenuState::CreateTObject, ABonus2MenuState::CreateTObjectInPlace,
                       ABonus2MenuState::InitialiseClass, ABonus2MenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABonus2MenuState), 4);

ABonus2MenuState::ABonus2MenuState() {}

ABonus2MenuState::~ABonus2MenuState() {}

void ABonus2MenuState::OnInsertion()
{
    m_oUnk2C.Unk7F06BA6C(TS16_LITERAL("\000B\000o\000n\000u\000s\000 \000S\000e\000l\000e\000c\000t\000i\000o\000n\000 \000B\000"), &lbl_80135224->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000B\000o\000n\000u\000s\0009\000"), &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void ABonus2MenuState::OnRemoval()
{
    if (m_iUnk159C != -1)
        lbl_800AD55C.m_pUnk28->m_pUnkC->GetSlot(lbl_800AD55C.m_iIndex).m_iUnk0 = 1;
    switch (m_iUnk159C) {
    case 0:
        lbl_801352C8->Unk7F08B1D4(TString8("BON9"));
        lbl_801352C8->Unk7F0894AC(TString8("BON9-001"), 0);
        break;
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
