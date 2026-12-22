// Original code for class ABonus1MenuState: the TClass object, GetClass,
// the functions the TClass is built from, the destructor and the
// OnRemoval handler.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F06B4D4.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F004000Elem.h"
#include "game/TUnk7F004000Data.h"
#include "game/TUnk7F004000Array.h"
#include "game/ABaseMenuState.h"

extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

class ABonus1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ABonus1MenuState();
    virtual void OnInsertion() __asm__("fn_7F055708");
    virtual void OnRemoval();

    ABonus1MenuState() __asm__("fn_7F05569C");
};

TClass *ABonus1MenuState::GetClass() const { return &ms_oClass; }
TObject *ABonus1MenuState::CreateTObject() { return (TObject *)new ABonus1MenuState(); }
TObject *ABonus1MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABonus1MenuState(); }
void ABonus1MenuState::InitialiseClass() {}
void ABonus1MenuState::DeinitialiseClass() {}
TClass ABonus1MenuState::ms_oClass("ABonus1MenuState", &ABaseMenuState::ms_oClass, ABonus1MenuState::CreateTObject, ABonus1MenuState::CreateTObjectInPlace,
                       ABonus1MenuState::InitialiseClass, ABonus1MenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABonus1MenuState), 4);

ABonus1MenuState::~ABonus1MenuState() {}

void ABonus1MenuState::OnRemoval()
{
    if (m_iUnk159C != -1)
    {
        lbl_800AD55C.m_pArray->m_pData->At(lbl_800AD55C.m_iIndex).m_iUnk00 = 1;
    }
    switch (m_iUnk159C)
    {
    case 0:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON1"));
        lbl_801352C8->Unk7F0894AC(TString8("BON1-001"), 0);
        break;
    case 1:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON2"));
        lbl_801352C8->Unk7F0894AC(TString8("BON2-001"), 0);
        break;
    case 2:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON3"));
        lbl_801352C8->Unk7F0894AC(TString8("BON3-001"), 0);
        break;
    case 3:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON4"));
        lbl_801352C8->Unk7F0894AC(TString8("BON4-001"), 0);
        break;
    case 4:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON5"));
        lbl_801352C8->Unk7F0894AC(TString8("BON5-001"), 0);
        break;
    case 5:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON6"));
        lbl_801352C8->Unk7F0894AC(TString8("BON6-001"), 0);
        break;
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
