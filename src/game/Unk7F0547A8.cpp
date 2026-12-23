// Unit 0x7F0547A8-0x7F054CCC: AAct2MenuState, the level menu of act 2.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/AApplication.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"

class AAct2MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AAct2MenuState();
    virtual ~AAct2MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL Unk7F054B78();
};

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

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

void AAct2MenuState::OnInsertion()
{
    m_oUnk2C.Unk7F06BA6C(TS16_LITERAL("\000A\000c\000t\000 \0002\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0002\000H\0000\0001\000:\000 \000H\000u\000b\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0002\000L\0000\0001\000:\000 \000R\000u\000i\000n\000F\000o\000r\000e\000s\000t\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0002\000L\0000\0002\000:\000 \000V\000e\000g\000T\000o\000w\000n\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0002\000L\0000\0004\000:\000 \000B\000o\000s\000s\000C\000a\000b\000b\000a\000g\000e\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AAct2MenuState::OnRemoval()
{
    TBOOL bLeft = TFALSE;
    if (m_iUnk159C != -1)
        g_oTheApp.m_pUnk28->m_pUnkC->GetSlot(g_oTheApp.m_iIndex).m_iUnk0 = 1;
    switch (m_iUnk159C) {
    case 0:
        bLeft = Unk7F054B78();
        lbl_801352C8->Unk7F08B2A8(TString8("A1L5"));
        lbl_801352C8->Unk7F0894AC(TString8("HUB2-001"), 0);
        break;
    case 1:
        bLeft = Unk7F054B78();
        lbl_801352C8->Unk7F08B1D4(TString8("A2L1"));
        lbl_801352C8->Unk7F0894AC(TString8("A2L1-001"), 0);
        break;
    case 2:
        bLeft = Unk7F054B78();
        lbl_801352C8->Unk7F08B1D4(TString8("A2L2"));
        lbl_801352C8->Unk7F0894AC(TString8("A2L2-001"), 0);
        break;
    case 3:
        bLeft = Unk7F054B78();
        lbl_801352C8->Unk7F08B1D4(TString8("A2L4"));
        lbl_801352C8->Unk7F0894AC(TString8("A2L4-001"), 0);
        break;
    default:
        Unk7F044DEC();
        break;
    }
    if (!bLeft)
        ABaseMenuState::OnRemoval();
}

// Leaves this menu and the state below it when it was opened as state 0x18.
TBOOL AAct2MenuState::Unk7F054B78()
{
    TBOOL bLeft = TFALSE;
    if (Unk7F045174() == 0x18) {
        bLeft = TTRUE;
        ABaseMenuState::OnRemoval();
        TUnkStateMgr::ms_pSingleton->PopCurrentState();
    }
    return bLeft;
}
