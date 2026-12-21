// Stub written by tools/gen_class_stubs.py: only the registration of
// class AInGameQuitState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

extern void *lbl_80135774 __asm__("lbl_80135774");
extern void *lbl_801351C8 __asm__("lbl_801351C8");
extern void *lbl_801351E8 __asm__("lbl_801351E8");

void *fn_7F18ECE0(void *a_pUnk, TINT a_iIndex) __asm__("fn_7F18ECE0");
void fn_7F06BA6C(void *a_pThis, void *a_pArg1, void *a_pArg2) __asm__("fn_7F06BA6C");
void fn_7F06B9DC(void *a_pThis, void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06B9DC");
void fn_7F06C580(void *a_pThis, void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06C580");
void fn_7F06BD38(void *a_pThis, TINT a_iArg) __asm__("fn_7F06BD38");
TINT fn_7F089E9C(void *a_pUnk) __asm__("fn_7F089E9C");
TINT fn_7F08A040(void *a_pUnk) __asm__("fn_7F08A040");
void fn_7F08A7E8(void *a_pUnk, TINT a_iArg) __asm__("fn_7F08A7E8");
void fn_7F08826C(void *a_pUnk) __asm__("fn_7F08826C");
void fn_7F050D14(void *a_pUnk, TINT a_iArg1, TINT a_iArg2) __asm__("Unk7F050D14__12TUnk7F05023Cii");
void fn_7F046234(void *a_pUnk) __asm__("fn_7F046234");

struct TUnk7F065C84 {
    TUINT8 m_aUnk00[0x4];
    TUINT8 m_oUnk04[0x30];
    TUINT8 m_oUnk34[0xd8];
    TUINT8 m_oUnk10C[0x268];
    TUINT8 m_oUnk374[0x78];
    TUINT8 m_oUnk3EC[0x194];
    TUINT8 m_oUnk580[0x10];
};

struct TUnk7F065C84Holder {
    TUINT8 m_aUnk00[0x58];
    TUnk7F065C84 *m_pUnk58;
};

struct TUnk7F086C1C {
    TUINT8 m_aUnk00[0x494];
    TINT m_iUnk494;
};

struct TUnk7F00A3E4Pair {
    TUnk7F00A3E4Pair(TINT a_iUnk00, TINT a_iUnk04)
        : m_iUnk00(a_iUnk00), m_iUnk04(a_iUnk04) {}

    TINT m_iUnk00;
    TINT m_iUnk04;
};

struct TUnk7F00A3E4 {
    TUINT8 m_aUnk00[0x138];
    TUnk7F00A3E4Pair m_oUnk138;
};

extern TUnk7F065C84Holder *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk7F00A3E4 *lbl_80135098 __asm__("lbl_80135098");

class TUnk7F06UI {
public:
    void Unk7F06BA6C(void *a_pArg1, void *a_pArg2) __asm__("fn_7F06BA6C");
    void Unk7F06B9DC(void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06B9DC");
    void Unk7F06C580(void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06C580");
    void Unk7F06BD38(TINT a_iArg) __asm__("fn_7F06BD38");

    TUINT8 m_aUnk[0x264];
};

class ABaseMenuState : public TObject {
public:
    static TClass ms_oClass;
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();

    virtual void Unk3() __asm__("fn_7F045094");
    virtual void Unk4() __asm__("fn_7F04516C");
    virtual void Unk5() __asm__("fn_7F044B78");
    virtual void Unk6() __asm__("fn_7F044C28");
    virtual void Unk7() __asm__("fn_7F044C90");
    virtual void Unk8() __asm__("fn_7F045748");
    virtual void Unk9() __asm__("fn_7F04568C");
    virtual void Unk10() __asm__("fn_7F044D04");
    virtual void Unk11() __asm__("fn_7F044D98");
    virtual void Unk12() __asm__("Unk7F045B04__10AGameState");
    virtual void Unk13() __asm__("fn_7F045064");
    virtual void Unk14() __asm__("Unk7F045B14__10AGameState");
    virtual void Unk15() __asm__("fn_7F045174");

    void Unk7F044DEC() __asm__("fn_7F044DEC");

    TUINT8 m_aUnk04[0x28];
    TUnk7F06UI m_oUnk2C;
    TUINT8 m_aUnk290[0x130c];
    TINT m_iUnk159C;
    TUINT8 m_aUnk15A0[0x28];
    TINT m_iUnk15C8;
};

class AInGameQuitState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AInGameQuitState();

    AInGameQuitState() __asm__("fn_7F04F9BC");

    virtual void Unk6();
    virtual void Unk7();
};

TClass *AInGameQuitState::GetClass() const { return &ms_oClass; }
TObject *AInGameQuitState::CreateTObject() { return (TObject *)new AInGameQuitState(); }
TObject *AInGameQuitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameQuitState(); }
void AInGameQuitState::InitialiseClass() {}
void AInGameQuitState::DeinitialiseClass() {}
TClass AInGameQuitState::ms_oClass("AInGameQuitState", &ABaseMenuState::ms_oClass, AInGameQuitState::CreateTObject, AInGameQuitState::CreateTObjectInPlace,
                       AInGameQuitState::InitialiseClass, AInGameQuitState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameQuitState), 4);

AInGameQuitState::AInGameQuitState() {}

AInGameQuitState::~AInGameQuitState() {}

void AInGameQuitState::Unk6()
{
    void *p1 = fn_7F18ECE0(lbl_80135774, 0x2f);
    void *p2 = fn_7F18ECE0(lbl_80135774, 0x30);
    void *p3 = fn_7F18ECE0(lbl_80135774, 0x31);
    void *p4 = fn_7F18ECE0(lbl_80135774, 0x32);

    m_oUnk2C.Unk7F06BA6C(p1, lbl_80135224->m_pUnk58->m_oUnk34);
    m_oUnk2C.Unk7F06BA6C(p2, lbl_80135224->m_pUnk58->m_oUnk04);
    m_oUnk2C.Unk7F06B9DC(p3, lbl_80135224->m_pUnk58->m_oUnk374, lbl_80135224->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(p4, lbl_80135224->m_pUnk58->m_oUnk374, lbl_80135224->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06C580(lbl_80135224->m_pUnk58->m_oUnk374, lbl_80135224->m_pUnk58->m_oUnk3EC, lbl_80135224->m_pUnk58->m_oUnk580);
    m_oUnk2C.Unk7F06BD38(1);
    ABaseMenuState::Unk6();
}

void AInGameQuitState::Unk7()
{
    switch (m_iUnk159C) {
    case 0: {
        lbl_80135098->m_oUnk138 = TUnk7F00A3E4Pair(0, 0);
        TUnk7F086C1C *pUnk = lbl_801352C8;
        if (fn_7F089E9C(pUnk) == 0 && fn_7F08A040(pUnk) == 0)
            fn_7F050D14(lbl_801351E8, 1, 0);
        fn_7F08A7E8(pUnk, 0);
        fn_7F08826C(pUnk);
        ABaseMenuState::Unk7();
        fn_7F046234(lbl_801351C8);
        lbl_801352C8->m_iUnk494 = 0;
        return;
    }
    case 1:
        Unk7F044DEC();
        break;
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::Unk7();
}
