// Registers class AAct1MenuState.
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

class AAct1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AAct1MenuState();
    virtual void OnInsertion() __asm__("fn_7F05427C");
    virtual void OnRemoval();

    AAct1MenuState() __asm__("fn_7F054210");

    TINT Unk7F054654() __asm__("fn_7F054654");
};

TClass *AAct1MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct1MenuState::CreateTObject() { return (TObject *)new AAct1MenuState(); }
TObject *AAct1MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct1MenuState(); }
void AAct1MenuState::InitialiseClass() {}
void AAct1MenuState::DeinitialiseClass() {}
TClass AAct1MenuState::ms_oClass("AAct1MenuState", &ABaseMenuState::ms_oClass, AAct1MenuState::CreateTObject, AAct1MenuState::CreateTObjectInPlace,
                       AAct1MenuState::InitialiseClass, AAct1MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct1MenuState), 4);

AAct1MenuState::~AAct1MenuState() {}

void AAct1MenuState::OnRemoval()
{
    TINT iResult = 0;
    if (m_iUnk159C != -1)
    {
        lbl_800AD55C.m_pArray->m_pData->At(lbl_800AD55C.m_iIndex).m_iUnk00 = 1;
    }
    switch (m_iUnk159C)
    {
    case 0:
        iResult = Unk7F054654();
        lbl_801352C8->Unk7F08B2A8(TString8("A1L2"));
        lbl_801352C8->Unk7F0894AC(TString8("HUB1-001"), 0);
        break;
    case 1:
        iResult = Unk7F054654();
        lbl_801352C8->Unk7F08B1D4(TString8("A1L1"));
        lbl_801352C8->Unk7F0894AC(TString8("A1L1-001"), 0);
        break;
    case 2:
        iResult = Unk7F054654();
        lbl_801352C8->Unk7F08B1D4(TString8("A1L2"));
        lbl_801352C8->Unk7F0894AC(TString8("A1L2-001"), 0);
        break;
    case 3:
        iResult = Unk7F054654();
        lbl_801352C8->Unk7F08B1D4(TString8("A1L3"));
        lbl_801352C8->Unk7F0894AC(TString8("A1L3-001"), 0);
        break;
    case 4:
        iResult = Unk7F054654();
        lbl_801352C8->Unk7F08B1D4(TString8("A1L4"));
        lbl_801352C8->Unk7F0894AC(TString8("A1L4-001"), 0);
        break;
    case 5:
        iResult = Unk7F054654();
        lbl_801352C8->Unk7F08B1D4(TString8("A1L5"));
        lbl_801352C8->Unk7F0894AC(TString8("A1L5-001"), 0);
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
