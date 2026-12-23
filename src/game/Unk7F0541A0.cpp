// Unit 0x7F0541A0-0x7F0547A8: AAct1MenuState, the level menu of act 1.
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

class AAct1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AAct1MenuState();
    virtual ~AAct1MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL Unk7F054654();
};

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TClass *AAct1MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct1MenuState::CreateTObject() { return (TObject *)new AAct1MenuState(); }
TObject *AAct1MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct1MenuState(); }
void AAct1MenuState::InitialiseClass() {}
void AAct1MenuState::DeinitialiseClass() {}
TClass AAct1MenuState::ms_oClass("AAct1MenuState", &ABaseMenuState::ms_oClass, AAct1MenuState::CreateTObject, AAct1MenuState::CreateTObjectInPlace,
                       AAct1MenuState::InitialiseClass, AAct1MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct1MenuState), 4);

AAct1MenuState::AAct1MenuState() {}

AAct1MenuState::~AAct1MenuState() {}

void AAct1MenuState::OnInsertion()
{
    m_oUnk2C.Unk7F06BA6C(TS16_LITERAL("\000A\000c\000t\000 \0001\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0001\000H\0000\0001\000:\000 \000H\000u\000b\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0001\000L\0000\0001\000:\000 \000S\000a\000n\000d\000b\000a\000r\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0001\000L\0000\0002\000:\000 \000C\000l\000i\000f\000f\000S\000h\000i\000p\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0001\000L\0000\0003\000:\000 \000S\000h\000o\000r\000e\000S\000u\000r\000v\000i\000v\000o\000r\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0001\000L\0000\0004\000:\000 \000C\000r\000a\000b\000T\000o\000w\000n\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000A\0000\0001\000L\0000\0005\000:\000 \000B\000o\000s\000s\000C\000a\000r\000a\000p\000a\000c\000e\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AAct1MenuState::OnRemoval()
{
    TBOOL bLeft = TFALSE;
    if (m_iUnk159C != -1)
        g_oTheApp.m_pUnk28->m_pUnkC->GetSlot(g_oTheApp.m_iIndex).m_iUnk0 = 1;
    switch (m_iUnk159C) {
    case 0:
        bLeft = Unk7F054654();
        lbl_801352C8->Unk7F08B2A8(TString8("A1L2"));
        lbl_801352C8->Unk7F0894AC(TString8("HUB1-001"), 0);
        break;
    case 1:
        bLeft = Unk7F054654();
        lbl_801352C8->Unk7F08B1D4(TString8("A1L1"));
        lbl_801352C8->Unk7F0894AC(TString8("A1L1-001"), 0);
        break;
    case 2:
        bLeft = Unk7F054654();
        lbl_801352C8->Unk7F08B1D4(TString8("A1L2"));
        lbl_801352C8->Unk7F0894AC(TString8("A1L2-001"), 0);
        break;
    case 3:
        bLeft = Unk7F054654();
        lbl_801352C8->Unk7F08B1D4(TString8("A1L3"));
        lbl_801352C8->Unk7F0894AC(TString8("A1L3-001"), 0);
        break;
    case 4:
        bLeft = Unk7F054654();
        lbl_801352C8->Unk7F08B1D4(TString8("A1L4"));
        lbl_801352C8->Unk7F0894AC(TString8("A1L4-001"), 0);
        break;
    case 5:
        bLeft = Unk7F054654();
        lbl_801352C8->Unk7F08B1D4(TString8("A1L5"));
        lbl_801352C8->Unk7F0894AC(TString8("A1L5-001"), 0);
        break;
    default:
        Unk7F044DEC();
        break;
    }
    if (!bLeft)
        ABaseMenuState::OnRemoval();
}

// Leaves this menu and the state below it when it was opened as state 0x17.
TBOOL AAct1MenuState::Unk7F054654()
{
    TBOOL bLeft = TFALSE;
    if (Unk7F045174() == 0x17) {
        bLeft = TTRUE;
        ABaseMenuState::OnRemoval();
        TUnkStateMgr::ms_pSingleton->PopCurrentState();
    }
    return bLeft;
}
