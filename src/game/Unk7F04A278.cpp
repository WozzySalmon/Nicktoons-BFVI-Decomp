// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACutSceneBrowserState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMemory.h"

class TUnk7F06B25C {
public:
    void fn_7F06B25C(TINT a_iValue) __asm__("fn_7F06B25C");

    TUINT8 m_aUnk00[0x64];
    TINT *m_pUnk64;
    TUINT8 m_aUnk68[0x3b4 - 0x68];
    TINT m_iUnk3B4;
    TUINT8 m_aUnk3B8[0x3c0 - 0x3b8];
};

class TUnk7F06E174Base {
public:
    TUINT8 m_aUnk[8];

    virtual void fn_7F06F100() __asm__("fn_7F06F100");
    virtual void fn_7F06E314() __asm__("fn_7F06E314");
    virtual void fn_7F18BF44() __asm__("fn_7F18BF44");
    virtual void fn_7F0741EC() __asm__("fn_7F0741EC");
    virtual void fn_7F18C3F0() __asm__("fn_7F18C3F0");
    virtual void fn_7F18C4A8() __asm__("fn_7F18C4A8");
    virtual void fn_7F18C750() __asm__("fn_7F18C750");
    virtual void fn_7F18C758() __asm__("fn_7F18C758");
    virtual void fn_7F18C740() __asm__("fn_7F18C740");
    virtual void fn_7F18C748() __asm__("fn_7F18C748");
    virtual void fn_7F0745FC() __asm__("Unk7F0745FC__12TUnk7F0741ECff");
    virtual void fn_7F18C4C8() __asm__("fn_7F18C4C8");
    virtual void fn_7F18C534() __asm__("fn_7F18C534");
    virtual void fn_7F18C710() __asm__("fn_7F18C710");
    virtual void fn_7F0747E0() __asm__("fn_7F0747E0");
    virtual void fn_7F18C718() __asm__("fn_7F18C718");
    virtual void fn_7F18C654() __asm__("fn_7F18C654");
    virtual void fn_7F18C5A0() __asm__("fn_7F18C5A0");
    virtual void fn_7F06E920() __asm__("fn_7F06E920");
    virtual void fn_7F06F228() __asm__("fn_7F06F228");
    virtual void fn_7F06F264() __asm__("fn_7F06F264");
    virtual void fn_7F06F1E8() __asm__("fn_7F06F1E8");
    virtual void fn_7F06EA30() __asm__("fn_7F06EA30");
    virtual void Unk7F0748A4() __asm__("Unk7F0748A4__12TUnk7F0741EC");
    virtual void Unk7F0748A8() __asm__("Unk7F0748A8__12TUnk7F0741EC");
    virtual void fn_7F06E5F4() __asm__("fn_7F06E5F4");
    virtual void fn_7F06F370() __asm__("Unk7F06F370__12TUnk7F06F088");
    virtual void fn_7F06F30C() __asm__("fn_7F06F30C");
    virtual void fn_7F06F2C4() __asm__("fn_7F06F2C4");
};

class TUnk7F06E174 : public TUnk7F06E174Base {
public:
    void fn_7F06F2A0(void *a_pRes, TINT a_iArg) __asm__("fn_7F06F2A0");

    TUINT8 m_aUnk0C[0x4bc - 0x0c];
    TUnk7F06B25C m_oUnk4BC;
    TUINT8 m_aUnk87C[0x9f0 - 0x87c];
};

class TUnk7F06B4D4 {
public:
    void fn_7F06BA6C(void *a_pText, void *a_pArg) __asm__("fn_7F06BA6C");
    TUnk7F06E174 *fn_7F06BC10(TINT a_iArg1, TINT a_iArg2, void *a_pArg3, void *a_pArg4) __asm__("fn_7F06BC10");
    void fn_7F06C580(void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06C580");
    void fn_7F06BD38(TINT a_iArg) __asm__("fn_7F06BD38");
    void fn_7F06C534() __asm__("fn_7F06C534");

    TUINT8 m_aUnk[0x264];
};

class TUnk7F008A70 {
public:
    void fn_7F00976C(TINT a_iArg1, TINT a_iArg2, TFLOAT a_fArg3) __asm__("fn_7F00976C");
    void fn_7F008E50(TFLOAT a_fDeltaTime) __asm__("fn_7F008E50");
    TINT fn_7F0097D0(TINT a_iIndex) __asm__("fn_7F0097D0");

    TUINT8 m_aUnk[0x20];
};

struct TUnk7F04A278Entry {
    void *m_pUnk0;
    const TCHAR *m_pUnk4;
};

struct TUnk7F04A278List {
    TINT m_iCount;
    TUnk7F04A278Entry *m_pEntries;
};

struct TUnk7F04A278Res {
    TUINT8 m_aUnk00[0x34];
    TUINT8 m_aUnk34[0x2a4 - 0x34];
    TUINT8 m_aUnk2A4[0x33c - 0x2a4];
    TUINT8 m_aUnk33C[0x374 - 0x33c];
    TUINT8 m_aUnk374[0x3ec - 0x374];
    TUINT8 m_aUnk3EC[0x580 - 0x3ec];
    TUINT8 m_aUnk580[0x10];
};

struct TUnk7F04A278Global {
    TUINT8 m_aUnk00[0x58];
    TUnk7F04A278Res *m_pUnk58;
};

class TUnk7F04A278ResMgr {
public:
    void *fn_7F18ECE0(TINT a_iIndex) __asm__("fn_7F18ECE0");
};

class TUnk801350BC {
public:
    void fn_7F0121C8(TINT a_iArg1, TINT a_iArg2, TFLOAT a_fArg3) __asm__("fn_7F0121C8");
};

class TUnk7F086C1C {
public:
    TBOOL fn_7F08A194(const TCHAR *a_pName) __asm__("fn_7F08A194");
};

class TUnk7F04A278StateMgr {
public:
    void *fn_7F04640C() __asm__("fn_7F04640C");
    void fn_7F0460C0(void *a_pState) __asm__("fn_7F0460C0");
};

class AMovieState {
public:
    AMovieState(void *a_pUnk, TINT a_iArg1, TINT a_iArg2, TINT a_iArg3) __asm__("fn_7F0427A4");

    TUINT8 m_aUnk[0x48c];
};

extern TUnk7F04A278ResMgr *lbl_80135774 __asm__("lbl_80135774");
extern TUnk7F04A278Global *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F04A278List *lbl_801351D0 __asm__("lbl_801351D0");
extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk7F04A278StateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();
    virtual void fn_7F045094() __asm__("fn_7F045094");
    virtual TBOOL fn_7F04516C() __asm__("fn_7F04516C");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0453F4");
    virtual void OnInsertion() __asm__("fn_7F044C28");
    virtual void OnRemoval() __asm__("fn_7F044C90");
    virtual void fn_7F045748() __asm__("fn_7F045748");
    virtual void fn_7F04568C() __asm__("fn_7F04568C");
    virtual void fn_7F044D04() __asm__("fn_7F044D04");
    virtual void fn_7F044D98() __asm__("fn_7F044D98");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TBOOL fn_7F045064() __asm__("fn_7F045064");
    virtual TBOOL Unk7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual TINT fn_7F045174() __asm__("fn_7F045174");

    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x28];
    TUnk7F06B4D4 m_oUnk2C;
    TUINT8 m_aUnk290[0x130c];
    TINT m_iUnk159C;
    TUnk7F008A70 m_oDisplay;
    TINT m_iUnk15C0;
    TINT m_iUnk15C4;
    TINT m_iUnk15C8;
};

class ACutSceneBrowserState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ACutSceneBrowserState();

    ACutSceneBrowserState() __asm__("fn_7F04A2E8");

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F04A5EC");
    virtual void OnInsertion() __asm__("fn_7F04A454");
    virtual void OnRemoval() __asm__("fn_7F04A88C");
    virtual void fn_7F044D04() __asm__("fn_7F04A8CC");
    virtual void fn_7F044D98() __asm__("fn_7F04A854");
    virtual TBOOL fn_7F04A7F8(const TCHAR *a_pName) __asm__("fn_7F04A7F8");

    TINT fn_7F04A930(TINT a_iValue) __asm__("fn_7F04A930");
    TCHAR *fn_7F04AB4C(TINT a_iIndex) __asm__("fn_7F04AB4C");

    TUnk7F06E174 *m_pUnk15CC;
    TINT m_iUnk15D0;
};

TClass *ACutSceneBrowserState::GetClass() const { return &ms_oClass; }
TObject *ACutSceneBrowserState::CreateTObject() { return (TObject *)new ACutSceneBrowserState(); }
TObject *ACutSceneBrowserState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACutSceneBrowserState(); }
void ACutSceneBrowserState::InitialiseClass() {}
void ACutSceneBrowserState::DeinitialiseClass() {}
TClass ACutSceneBrowserState::ms_oClass("ACutSceneBrowserState", &ABaseMenuState::ms_oClass, ACutSceneBrowserState::CreateTObject, ACutSceneBrowserState::CreateTObjectInPlace,
                       ACutSceneBrowserState::InitialiseClass, ACutSceneBrowserState::DeinitialiseClass, 0x10000,
                       sizeof(ACutSceneBrowserState), 4);

ACutSceneBrowserState::~ACutSceneBrowserState() {}

TINT ACutSceneBrowserState::fn_7F04A930(TINT a_iValue)
{
    switch (a_iValue) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 27;
    case 6: return 5;
    case 7: return 6;
    case 8: return 28;
    case 9: return 7;
    case 10: return 8;
    case 11: return 29;
    case 12: return 9;
    case 13: return 10;
    case 14: return 11;
    case 15: return 30;
    case 16: return 12;
    case 17: return 13;
    case 18: return 31;
    case 19: return 14;
    case 20: return 15;
    case 21: return 32;
    case 22: return 16;
    case 23: return -1;
    case 24: return -1;
    case 25: return 17;
    case 26: return 18;
    case 27: return 19;
    case 28: return 33;
    case 29: return 20;
    case 30: return 21;
    case 31: return 22;
    case 32: return 25;
    case 33: return 26;
    default: return -1;
    }
}

void ACutSceneBrowserState::OnInsertion()
{
    TUnk7F04A278ResMgr *pMgr = lbl_80135774;
    void *pRes = pMgr->fn_7F18ECE0(0x98);
    m_oUnk2C.fn_7F06BA6C(pRes, &lbl_80135224->m_pUnk58->m_aUnk34);
    m_pUnk15CC = m_oUnk2C.fn_7F06BC10(0, 4, &lbl_80135224->m_pUnk58->m_aUnk2A4, &lbl_80135224->m_pUnk58->m_aUnk33C);

    for (TINT i = 0; i < lbl_801351D0->m_iCount; i++) {
        TINT iIndex = fn_7F04A930(i);
        if (iIndex != -1) {
            const TCHAR *pName;
            if (lbl_801352C8->fn_7F08A194(lbl_801351D0->m_pEntries[iIndex].m_pUnk4))
                pName = fn_7F04AB4C(iIndex);
            else
                pName = lbl_801351D0->m_pEntries[iIndex].m_pUnk4;
            if (fn_7F04A7F8(pName) == 1)
                m_pUnk15CC->fn_7F06F2A0(pMgr->fn_7F18ECE0(iIndex + 0x99), 1);
        }
    }

    m_pUnk15CC->fn_7F06F2C4();
    m_pUnk15CC->m_oUnk4BC.fn_7F06B25C(0);
    m_oUnk2C.fn_7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.fn_7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

TBOOL ACutSceneBrowserState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (lbl_801351C8->fn_7F04640C() == this) {
        m_oDisplay.fn_7F008E50(a_fDeltaTime);
        if (m_iUnk15C0 == 0) {
            if (m_oDisplay.fn_7F0097D0(0) != 0) {
                m_oUnk2C.fn_7F06C534();
                return 1;
            }
        }
        if (m_iUnk15D0 == 1) {
            if (m_oDisplay.fn_7F0097D0(1) == 0)
                m_iUnk15D0 = 0;
        }
        TINT iSelected = -1;
        if (m_iUnk15D0 == 0) {
            if (m_oDisplay.fn_7F0097D0(1) == 1) {
                iSelected = m_pUnk15CC->m_oUnk4BC.m_pUnk64[m_pUnk15CC->m_oUnk4BC.m_iUnk3B4];
            }
        }
        if (iSelected > -1) {
            lbl_801350BC->fn_7F0121C8(1, 0, 0.0f);
            void *pSelected = 0;
            for (TINT i = 0; i < lbl_801351D0->m_iCount; i++) {
                TINT iIndex = fn_7F04A930(i);
                if (iIndex != -1) {
                    const TCHAR *pName;
                    if (lbl_801352C8->fn_7F08A194(lbl_801351D0->m_pEntries[iIndex].m_pUnk4))
                        pName = fn_7F04AB4C(iIndex);
                    else
                        pName = lbl_801351D0->m_pEntries[iIndex].m_pUnk4;
                    if (fn_7F04A7F8(pName) == 1) {
                        if (--iSelected < 0) {
                            pSelected = lbl_801351D0->m_pEntries[iIndex].m_pUnk0;
                            break;
                        }
                    }
                }
            }
            lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) AMovieState(pSelected, 1, 0, 0));
        }
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}
