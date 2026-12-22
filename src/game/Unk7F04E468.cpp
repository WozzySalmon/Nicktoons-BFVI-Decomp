// Original code for class AInGameLeaveState: the TClass object, GetClass,
// the functions the TClass is built from and the destructor.
#include <new>
#include "toshi/TObject.h"
#include "game/TUnk7F06B4D4.h"
#include "game/ABaseMenuState.h"

class TUnk7F04E544Key {
public:
    TUINT32 m_uiUnk0;
    TUINT32 m_uiUnk4;
};

class TUnk7F04E544Res {
public:
    TUINT8 m_aUnk00[0x34];
    TUINT8 m_aUnk34[0x10c - 0x34];
    TUINT8 m_aUnk10C[0x374 - 0x10c];
    TUINT8 m_aUnk374[0x3ec - 0x374];
    TUINT8 m_aUnk3EC[0x580 - 0x3ec];
    TUINT8 m_aUnk580[4];
};

class TUnk7F04E544Global {
public:
    TUINT8 m_aUnk[0x58];
    TUnk7F04E544Res *m_pUnk58;
};

class TUnk7F04E620Entry {
public:
    TUINT8 m_aUnk[0x10];
    void *m_pUnk10;
};

class TUnk7F04E620Global {
public:
    TUINT8 m_aUnk[0x138];
    TUnk7F04E544Key m_oKey;
};

class TUnk7F04E620State {
public:
    TUINT8 m_aUnk[0x494];
    TINT m_iUnk494;
};

extern TUnk7F04E544Global *lbl_80135224 __asm__("lbl_80135224");
extern void *lbl_80135774 __asm__("lbl_80135774");
extern void *lbl_8013558C __asm__("lbl_8013558C");
extern TUnk7F04E620Global *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F04E620State *lbl_801352C8 __asm__("lbl_801352C8");

void *fn_7F18ECE0(void *a_pObject, TINT a_iIndex) __asm__("fn_7F18ECE0");
void fn_7F06BA6C(TUnk7F06B4D4 *a_pUI, void *a_pText, void *a_pArg) __asm__("fn_7F06BA6C");
void fn_7F06B9DC(TUnk7F06B4D4 *a_pUI, void *a_pText, void *a_pArg1, void *a_pArg2) __asm__("fn_7F06B9DC");
void fn_7F06C580(TUnk7F06B4D4 *a_pUI, void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06C580");
void fn_7F06BD38(TUnk7F06B4D4 *a_pUI, TINT a_iArg) __asm__("fn_7F06BD38");
TUnk7F04E620Entry *fn_7F10E30C(void *a_pManager, void *a_pKey) __asm__("fn_7F10E30C");
void fn_7F10DF60(void *a_pManager, void *a_pObject) __asm__("fn_7F10DF60");
void fn_7F044DEC(void *a_pThis) __asm__("fn_7F044DEC");

class AInGameLeaveState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AInGameLeaveState();
    virtual void OnInsertion();
    virtual void OnRemoval();

    AInGameLeaveState();
};

TClass *AInGameLeaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameLeaveState::CreateTObject() { return (TObject *)new AInGameLeaveState(); }
TObject *AInGameLeaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameLeaveState(); }
void AInGameLeaveState::InitialiseClass() {}
void AInGameLeaveState::DeinitialiseClass() {}
TClass AInGameLeaveState::ms_oClass("AInGameLeaveState", &ABaseMenuState::ms_oClass, AInGameLeaveState::CreateTObject, AInGameLeaveState::CreateTObjectInPlace,
                       AInGameLeaveState::InitialiseClass, AInGameLeaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameLeaveState), 4);

AInGameLeaveState::AInGameLeaveState() {}

AInGameLeaveState::~AInGameLeaveState() {}

void AInGameLeaveState::OnInsertion()
{
    void *pText1 = fn_7F18ECE0(lbl_80135774, 0x2e);
    void *pText2 = fn_7F18ECE0(lbl_80135774, 0x31);
    void *pText3 = fn_7F18ECE0(lbl_80135774, 0x32);
    fn_7F06BA6C(&m_oUnk2C, pText1, &lbl_80135224->m_pUnk58->m_aUnk34);
    fn_7F06B9DC(&m_oUnk2C, pText2, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    fn_7F06B9DC(&m_oUnk2C, pText3, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    fn_7F06C580(&m_oUnk2C, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    fn_7F06BD38(&m_oUnk2C, 1);
    ABaseMenuState::OnInsertion();
}

void AInGameLeaveState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        TUnk7F04E620Global *pGlobal = lbl_80135098;
        void *pManager = lbl_8013558C;
        TUnk7F04E544Key oKey = pGlobal->m_oKey;
        TUnk7F04E620Entry *pEntry = fn_7F10E30C(pManager, &oKey);
        fn_7F10DF60(pManager, pEntry->m_pUnk10);
        TUnk7F04E544Key oZero;
        oZero.m_uiUnk0 = 0;
        oZero.m_uiUnk4 = 0;
        pGlobal->m_oKey = oZero;
        lbl_801352C8->m_iUnk494 = 0;
        break;
    }
    case 1:
        fn_7F044DEC(this);
        break;
    default:
        fn_7F044DEC(this);
        break;
    }
    ABaseMenuState::OnRemoval();
}
