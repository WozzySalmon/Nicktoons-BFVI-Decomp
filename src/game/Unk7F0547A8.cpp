// Registers class AAct2MenuState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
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

class AAct2MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AAct2MenuState();
    virtual void OnInsertion() __asm__("fn_7F054884");
    virtual void OnRemoval();

    AAct2MenuState();

    TINT Unk7F054B78() __asm__("fn_7F054B78");
};

TClass *AAct2MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct2MenuState::CreateTObject() { return (TObject *)new AAct2MenuState(); }
TObject *AAct2MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct2MenuState(); }
void AAct2MenuState::InitialiseClass() {}
void AAct2MenuState::DeinitialiseClass() {}
TClass AAct2MenuState::ms_oClass("AAct2MenuState", &ABaseMenuState::ms_oClass, AAct2MenuState::CreateTObject, AAct2MenuState::CreateTObjectInPlace,
                       AAct2MenuState::InitialiseClass, AAct2MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct2MenuState), 4);

AAct2MenuState::AAct2MenuState() {}

AAct2MenuState::~AAct2MenuState() {}

void AAct2MenuState::OnRemoval()
{
    TINT iResult = 0;
    if (m_iUnk159C != -1)
    {
        lbl_800AD55C.m_pArray->m_pData->At(lbl_800AD55C.m_iIndex).m_iUnk00 = 1;
    }
    switch (m_iUnk159C)
    {
    case 0:
        iResult = Unk7F054B78();
        lbl_801352C8->Unk7F08B2A8(TString8("A1L5"));
        lbl_801352C8->Unk7F0894AC(TString8("HUB2-001"), 0);
        break;
    case 1:
        iResult = Unk7F054B78();
        lbl_801352C8->Unk7F08B1D4(TString8("A2L1"));
        lbl_801352C8->Unk7F0894AC(TString8("A2L1-001"), 0);
        break;
    case 2:
        iResult = Unk7F054B78();
        lbl_801352C8->Unk7F08B1D4(TString8("A2L2"));
        lbl_801352C8->Unk7F0894AC(TString8("A2L2-001"), 0);
        break;
    case 3:
        iResult = Unk7F054B78();
        lbl_801352C8->Unk7F08B1D4(TString8("A2L4"));
        lbl_801352C8->Unk7F0894AC(TString8("A2L4-001"), 0);
        break;
    default:
        Unk7F044DEC();
        break;
    }
    if (iResult == 0)
    {
        ABaseMenuState::OnRemoval();
    }
}
