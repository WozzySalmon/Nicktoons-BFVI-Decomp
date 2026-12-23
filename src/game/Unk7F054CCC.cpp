// Unit 0x7F054CCC-0x7F05517C: AAct3MenuState, the level menu of act 3.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"

class AAct3MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AAct3MenuState();
    virtual ~AAct3MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL Unk7F055028();
};

extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");

TClass *AAct3MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct3MenuState::CreateTObject() { return (TObject *)new AAct3MenuState(); }
TObject *AAct3MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct3MenuState(); }
void AAct3MenuState::InitialiseClass() {}
void AAct3MenuState::DeinitialiseClass() {}
TClass AAct3MenuState::ms_oClass("AAct3MenuState", &ABaseMenuState::ms_oClass, AAct3MenuState::CreateTObject, AAct3MenuState::CreateTObjectInPlace,
                       AAct3MenuState::InitialiseClass, AAct3MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct3MenuState), 4);

AAct3MenuState::AAct3MenuState() {}

AAct3MenuState::~AAct3MenuState() {}

void AAct3MenuState::OnInsertion()
{
    m_oUnk2C.Unk7F06BA6C(TS16_LITERAL("\000A\000c\000t\000 \0003\000"), &lbl_80135224->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0003\000H\0000\0001\000:\000 \000H\000u\000b\000"), &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0003\000L\0000\0002\000:\000 \000V\000o\000l\000c\000a\000n\000i\000c\000 \000A\000s\000c\000e\000n\000t\000"), &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0003\000L\0000\0003\000:\000 \000B\000o\000s\000s\000 \000V\000o\000r\000t\000e\000x\000"), &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AAct3MenuState::OnRemoval()
{
    TBOOL bLeft = TFALSE;
    if (m_iUnk159C != -1)
        lbl_800AD55C.m_pUnk28->m_pUnkC->GetSlot(lbl_800AD55C.m_iIndex).m_iUnk0 = 1;
    switch (m_iUnk159C) {
    case 0:
        bLeft = Unk7F055028();
        lbl_801352C8->Unk7F08B2A8(TString8("A2L4"));
        lbl_801352C8->Unk7F0894AC(TString8("HUB3-001"), 0);
        break;
    case 1:
        bLeft = Unk7F055028();
        lbl_801352C8->Unk7F08B1D4(TString8("A3L2"));
        lbl_801352C8->Unk7F0894AC(TString8("A3L2-001"), 0);
        break;
    case 2:
        bLeft = Unk7F055028();
        lbl_801352C8->Unk7F08B1D4(TString8("A3L3"));
        lbl_801352C8->Unk7F0894AC(TString8("A3L3-001"), 0);
        break;
    default:
        Unk7F044DEC();
        break;
    }
    if (!bLeft)
        ABaseMenuState::OnRemoval();
}

// Leaves this menu and the state below it when it was opened as state 0x19.
TBOOL AAct3MenuState::Unk7F055028()
{
    TBOOL bLeft = TFALSE;
    if (Unk7F045174() == 0x19) {
        bLeft = TTRUE;
        ABaseMenuState::OnRemoval();
        lbl_801351C8->Unk7F046234();
    }
    return bLeft;
}
