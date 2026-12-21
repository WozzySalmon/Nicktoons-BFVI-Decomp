// Stub written by tools/gen_class_stubs.py: only the registration of
// class AConfirmCreateSaveGameMenuState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"

class TUnk7F086C1C;

class TUnk7F0A7A10 {
public:
    void fn_7F0A7AB4() __asm__("fn_7F0A7AB4");
};

class TUnk800AD55CEntry {
public:
    TUINT8 m_aUnk[0xc];
    TINT m_iUnkC;
    TUnk7F0A7A10 m_oUnk10;
};

class TUnk800AD55CNode {
public:
    TUINT8 m_aUnk[0xc];
    TUnk800AD55CEntry *m_pUnkC;
};

class TUnk800AD55C {
public:
    void fn_7F004F50(TINT a_iArg) __asm__("fn_7F004F50");

    TUINT8 m_aUnk[0x28];
    TUnk800AD55CNode *m_pUnk28;
    TUnk7F0A7A10 *m_pUnk2C;
};

class TUnk7F0ADD3C {
public:
    TUINT8 m_aUnk[0x35c];
    TINT m_iUnk35C;
};

class TUnk7F086C1C {
public:
    void fn_7F0894AC(const TString8 &a_rString, TINT a_iArg) __asm__("fn_7F0894AC");

    TUINT8 m_aUnk00[0x494];
    TINT m_iUnk494;
};

extern TUnk800AD55C lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();
    static TClass ms_oClass;

    virtual void Unk7F045094() __asm__("fn_7F045094");
    virtual void Unk7F04516C() __asm__("fn_7F04516C");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F044B78");
    virtual void OnInsertion() __asm__("fn_7F044C28");
    virtual void OnRemoval() __asm__("fn_7F044C90");
    virtual void Unk7F045748() __asm__("fn_7F045748");
    virtual void Unk7F04568C() __asm__("fn_7F04568C");
    virtual void Unk7F044D04() __asm__("fn_7F044D04");
    virtual void Unk7F044D98() __asm__("fn_7F044D98");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TBOOL Unk7F045064() __asm__("fn_7F045064");
    virtual TBOOL Unk7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual TINT Unk7F045174() __asm__("fn_7F045174");

    void fn_7F050CE4(TINT a_iKind) __asm__("Unk7F050CE4__14ABaseMenuStatei");
    void fn_7F044DEC() __asm__("fn_7F044DEC");
};

class ACreateSaveGameMenuState : public ABaseMenuState {
public:
    ACreateSaveGameMenuState() __asm__("fn_7F056864");
    void fn_7F056C48(TINT a_iArg) __asm__("fn_7F056C48");

    TUINT8 m_aUnk[0x15d4];
};

class AInGameDisableAutosaveState : public ABaseMenuState {
public:
    AInGameDisableAutosaveState() __asm__("fn_7F065428");

    TUINT8 m_aUnk[0x15c8];
    TINT m_iUnk15CC;
};

class AConfirmCreateSaveGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AConfirmCreateSaveGameMenuState();
    virtual void OnRemoval();

    AConfirmCreateSaveGameMenuState() __asm__("fn_7F05604C");

    void fn_7F056338() __asm__("fn_7F056338");

    TUINT8 m_aUnk04[0x28];
    TUINT8 m_oUnk2C[0x1570];
    TINT m_iUnk159C;
    TUINT8 m_aUnk15A0[0x2c];
    TINT m_iUnk15CC;
};

TClass *AConfirmCreateSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *AConfirmCreateSaveGameMenuState::CreateTObject() { return (TObject *)new AConfirmCreateSaveGameMenuState(); }
TObject *AConfirmCreateSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmCreateSaveGameMenuState(); }
void AConfirmCreateSaveGameMenuState::InitialiseClass() {}
void AConfirmCreateSaveGameMenuState::DeinitialiseClass() {}
TClass AConfirmCreateSaveGameMenuState::ms_oClass("AConfirmCreateSaveGameMenuState", &ABaseMenuState::ms_oClass, AConfirmCreateSaveGameMenuState::CreateTObject, AConfirmCreateSaveGameMenuState::CreateTObjectInPlace,
                       AConfirmCreateSaveGameMenuState::InitialiseClass, AConfirmCreateSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmCreateSaveGameMenuState), 4);

AConfirmCreateSaveGameMenuState::~AConfirmCreateSaveGameMenuState() {}

void AConfirmCreateSaveGameMenuState::OnRemoval()
{
    TINT iState = m_iUnk159C;
    switch (iState) {
    case 0: {
        ACreateSaveGameMenuState *pState = new (lbl_801361A0) ACreateSaveGameMenuState();
        pState->fn_7F056C48(m_iUnk15CC);
        pState->fn_7F050CE4(0x24);
        break;
    }
    case 1: {
        fn_7F056338();
        TBOOL bFlag = lbl_801354F0->m_iUnk35C != 0;
        if (bFlag) {
            AInGameDisableAutosaveState *pState = new (lbl_801361A0) AInGameDisableAutosaveState();
            if (lbl_801354F0->m_iUnk35C == 2)
                pState->m_iUnk15CC = 0;
            pState->fn_7F050CE4(0xa);
        } else {
            lbl_800AD55C.fn_7F004F50(0);
            lbl_800AD55C.m_pUnk2C->fn_7F0A7AB4();
            TUnk800AD55CEntry *pEntry = lbl_800AD55C.m_pUnk28->m_pUnkC;
            pEntry->m_oUnk10.fn_7F0A7AB4();
            pEntry->m_iUnkC = iState;
            lbl_801352C8->fn_7F0894AC(TString8("A1L1-001"), 0);
            AInGameDisableAutosaveState *pState = new (lbl_801361A0) AInGameDisableAutosaveState();
            pState->m_iUnk15CC = bFlag;
            pState->fn_7F050CE4(0xa);
        }
        break;
    }
    default: {
        fn_7F056338();
        TBOOL bFlag = lbl_801354F0->m_iUnk35C != 0;
        if (!bFlag)
            fn_7F044DEC();
        break;
    }
    }
    ABaseMenuState::OnRemoval();
}
