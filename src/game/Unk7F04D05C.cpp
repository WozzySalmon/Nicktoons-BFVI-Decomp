// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFailedAutosaveMenuState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();

    virtual void Unk7F045094() __asm__("fn_7F045094");
    virtual TBOOL Unk7F04516C() __asm__("fn_7F04516C");
    virtual TBOOL Unk7F044B78(TFLOAT a_fDeltaTime) __asm__("fn_7F044B78");
    virtual void OnInsertion() __asm__("fn_7F044C28");
    virtual void OnRemoval() __asm__("fn_7F044C90");
    virtual void Unk7F045748() __asm__("fn_7F045748");
    virtual void Unk7F04568C(void *a_pPrevious) __asm__("fn_7F04568C");
    virtual void Unk7F044D04() __asm__("fn_7F044D04");
    virtual void Unk7F044D98() __asm__("fn_7F044D98");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TBOOL Unk7F045064() __asm__("fn_7F045064");
    virtual TBOOL Unk7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual TINT Unk7F045174() __asm__("fn_7F045174");
    static TClass ms_oClass;
};

class AFailedAutosaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AFailedAutosaveMenuState();

    AFailedAutosaveMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TUINT8 m_aUnk04[0x28];
    TUINT8 m_aUnk2C[0x1570];
    TINT m_iUnk159C;
    TUINT8 m_aUnk15A0[0x2C];
};

// Data used by the autosave menu states, reached by their addresses.
struct TUnk7F0MenuData {
    TUINT8 m_aUnk00[0x4C];
    TUINT8 m_aUnk4C[0x10C - 0x4C];
    TUINT8 m_aUnk10C[0x374 - 0x10C];
    TUINT8 m_aUnk374[0x3EC - 0x374];
    TUINT8 m_aUnk3EC[0x580 - 0x3EC];
    TUINT8 m_aUnk580[0x4];
};

struct TUnk7F0Global {
    TUINT8 m_aUnk00[0x58];
    TUnk7F0MenuData *m_pUnk58;
};

extern TUnk7F0Global *lbl_80135224 __asm__("lbl_80135224");
extern void *lbl_80135774 __asm__("lbl_80135774");
extern void *lbl_801351C8 __asm__("lbl_801351C8");
extern void *lbl_801354F0 __asm__("lbl_801354F0");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

void *fn_7F18ECE0(void *a_pMgr, TINT a_iId) __asm__("fn_7F18ECE0");
void fn_7F06BA6C(void *a_pMenu, void *a_pRes, void *a_pUnk) __asm__("fn_7F06BA6C");
void fn_7F06B9DC(void *a_pMenu, void *a_pRes, void *a_pUnk1, void *a_pUnk2) __asm__("fn_7F06B9DC");
void fn_7F06C580(void *a_pMenu, void *a_pUnk1, void *a_pUnk2, void *a_pUnk3) __asm__("fn_7F06C580");
void fn_7F06BD38(void *a_pMenu, TINT a_iFlag) __asm__("fn_7F06BD38");
void fn_7F0ADED8(void *a_pMgr, TINT a_iId) __asm__("fn_7F0ADED8");
void fn_7F0460C0(void *a_pMgr, void *a_pState) __asm__("fn_7F0460C0");
void fn_7F050CE4(void *a_pState, TINT a_iKind) __asm__("Unk7F050CE4__14ABaseMenuStatei");

class ASyncAutosaveState : public TObject {
public:
    ASyncAutosaveState() __asm__("__18ASyncAutosaveState");
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();

    TUINT8 m_aUnk[0x2D0];
};

class AInGameDisableAutosaveState : public TObject {
public:
    AInGameDisableAutosaveState() __asm__("fn_7F065428");

    TUINT8 m_aUnk[0x15CC];
};

TClass *AFailedAutosaveMenuState::GetClass() const { return &ms_oClass; }
TObject *AFailedAutosaveMenuState::CreateTObject() { return (TObject *)new AFailedAutosaveMenuState(); }
TObject *AFailedAutosaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFailedAutosaveMenuState(); }
void AFailedAutosaveMenuState::InitialiseClass() {}
void AFailedAutosaveMenuState::DeinitialiseClass() {}
TClass AFailedAutosaveMenuState::ms_oClass("AFailedAutosaveMenuState", &ABaseMenuState::ms_oClass, AFailedAutosaveMenuState::CreateTObject, AFailedAutosaveMenuState::CreateTObjectInPlace,
                       AFailedAutosaveMenuState::InitialiseClass, AFailedAutosaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AFailedAutosaveMenuState), 4);

AFailedAutosaveMenuState::AFailedAutosaveMenuState() {}

AFailedAutosaveMenuState::~AFailedAutosaveMenuState() {}

void AFailedAutosaveMenuState::OnInsertion()
{
    void *pRes1 = fn_7F18ECE0(lbl_80135774, 0x67);
    void *pRes2 = fn_7F18ECE0(lbl_80135774, 0x5F);
    void *pRes3 = fn_7F18ECE0(lbl_80135774, 0x66);

    fn_7F06BA6C(m_aUnk2C, pRes1, lbl_80135224->m_pUnk58->m_aUnk4C);
    fn_7F06B9DC(m_aUnk2C, pRes2, lbl_80135224->m_pUnk58->m_aUnk374, lbl_80135224->m_pUnk58->m_aUnk10C);
    fn_7F06B9DC(m_aUnk2C, pRes3, lbl_80135224->m_pUnk58->m_aUnk374, lbl_80135224->m_pUnk58->m_aUnk10C);
    fn_7F06C580(m_aUnk2C, lbl_80135224->m_pUnk58->m_aUnk374, lbl_80135224->m_pUnk58->m_aUnk3EC, lbl_80135224->m_pUnk58->m_aUnk580);
    fn_7F06BD38(m_aUnk2C, 0);
    ABaseMenuState::OnInsertion();
}

void AFailedAutosaveMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        ASyncAutosaveState *pState = new ASyncAutosaveState();
        pState->Unk16();
        fn_7F0460C0(lbl_801351C8, pState);
        break;
    }
    case 1: {
        fn_7F0ADED8(lbl_801354F0, -6);
        AInGameDisableAutosaveState *pState = new (lbl_801361A0) AInGameDisableAutosaveState();
        fn_7F050CE4(pState, 0xA);
        break;
    }
    default:
        fn_7F0ADED8(lbl_801354F0, -6);
        break;
    }
    ABaseMenuState::OnRemoval();
}
