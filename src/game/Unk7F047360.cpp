// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AAudioSettingsMenuState and InGameOptionsTrySavingState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

struct TUnkMenu {
    TUINT8 m_aUnk[0x48];
    TUINT32 m_uiFlags;
    TUINT8 m_aUnk2[0x160 - 0x4c];

    void fn_7F06BF5C(TBOOL a_bFlag) __asm__("fn_7F06BF5C");
    void fn_7F06B808() __asm__("fn_7F06B808");
};

struct TUnkObj420 {
    TUINT8 m_aUnk[4];
};

struct TUnkAD584C {
    TUINT8 m_aUnk0[0x420];
    TUnkObj420 m_o420;
    TUINT8 m_aUnk420[0xb];
    TUINT8 m_ui42f;
};

struct TUnk800AD584 {
    TUINT8 m_aUnk[0xc];
    TUnkAD584C *m_pC;
};

struct TUnk801350BC {
    TUINT8 m_aUnk[4];
};

struct TUnk80135138 {
    TUINT8 m_aUnk[0x74];
    TBOOL m_b74;
};

extern TUnk800AD584 *lbl_800AD584[] __asm__("lbl_800AD584");
extern TUnk801350BC *lbl_801350440 __asm__("lbl_801350BC");
extern TUnk80135138 *lbl_80135138 __asm__("lbl_80135138");

TINT fn_7F015FEC() __asm__("fn_7F015FEC");
void fn_7F015F7C(TINT a_iValue) __asm__("fn_7F015F7C");
TFLOAT fn_7F015E80() __asm__("fn_7F015E80");
TFLOAT fn_7F015EA8() __asm__("fn_7F015EA8");
TFLOAT fn_7F015EDC() __asm__("fn_7F015EDC");
void fn_7F015B84(TFLOAT a_fValue) __asm__("fn_7F015B84");
void fn_7F015BD8(TFLOAT a_fValue) __asm__("fn_7F015BD8");
void fn_7F015C48(TFLOAT a_fValue) __asm__("fn_7F015C48");
TINT fn_7F01246C(void *a_pObj) __asm__("fn_7F01246C");
void fn_7F0121C8(void *a_pObj, TINT a_iArg1, TINT a_iArg2, TFLOAT a_fArg3) __asm__("fn_7F0121C8");
void fn_7F0A815C(void *a_pObj, TUINT8 a_uiValue) __asm__("Unk7F0A815C__12TUnk7F0A7F4CUc");
void fn_7F0A86A8(void *a_pThis) __asm__("fn_7F0A86A8");
void fn_7F044DEC(void *a_pThis) __asm__("fn_7F044DEC");
void fn_7F044C90(void *a_pThis) __asm__("fn_7F044C90");

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();
    static TClass ms_oClass;
};

class SaveLoadSKU : public TObject {
public:
    SaveLoadSKU(TUnk800AD584 *a_pData, TBOOL a_bFlag) __asm__("fn_7F0A83C4");
    virtual ~SaveLoadSKU();
    static TClass ms_oClass;

    TUINT8 m_aUnk[0x2d0 - 4];
};

class AAudioSettingsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AAudioSettingsMenuState();

    AAudioSettingsMenuState();

    virtual void fn_7F045094() __asm__("fn_7F045094");
    virtual void fn_7F04516C() __asm__("fn_7F04516C");
    virtual void fn_7F0478D0() __asm__("fn_7F0478D0");
    virtual void fn_7F047580() __asm__("fn_7F047580");
    virtual void fn_7F047824() __asm__("fn_7F047824");
    virtual void fn_7F045748() __asm__("fn_7F045748");
    virtual void fn_7F04568C() __asm__("fn_7F04568C");
    virtual void fn_7F044D04() __asm__("fn_7F044D04");
    virtual void fn_7F044D98() __asm__("fn_7F044D98");
    virtual void fn_7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual void fn_7F045064() __asm__("fn_7F045064");
    virtual void fn_7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual TINT fn_7F045174() __asm__("fn_7F045174");

    void fn_7F047BAC(TBOOL a_bFlag) __asm__("fn_7F047BAC");
    void Unk7F047C24();
    void Unk7F047C80();

    TUINT8 m_aUnk0[0x28];
    TUnkMenu m_oMenu;
    TUINT8 m_aUnk1[0x159c - 0x18c];
    TINT m_iState159c;
    TUINT8 m_aUnk2[0x15cc - 0x15a0];
    void *m_p15cc;
    void *m_p15d0;
    void *m_p15d4;
    void *m_p15d8;
    void *m_p15dc;
    TINT m_i15e0;
    TUINT8 m_b15e4;
    TUINT8 m_aPad15e5[3];
    TFLOAT m_f15e8;
    TFLOAT m_f15ec;
    TFLOAT m_f15f0;
    TINT m_i15f4;
    TFLOAT m_f15f8;
    TINT m_i15fc;
};

class InGameOptionsTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    virtual ~InGameOptionsTrySavingState() {};
    InGameOptionsTrySavingState(AAudioSettingsMenuState *a_pMenu);

    virtual void fn_7F045AF8() __asm__("Unk7F045AF8__10AGameState");
    virtual void fn_7F045AFC() __asm__("Unk7F045AFC__10AGameState");
    virtual void fn_7F0A8AC0() __asm__("fn_7F0A8AC0");
    virtual void fn_7F0A8688() __asm__("fn_7F0A8688");
    virtual void Unk7F047444();
    virtual void fn_7F045748() __asm__("fn_7F045748");
    virtual void fn_7F04568C() __asm__("fn_7F04568C");
    virtual void fn_7F0A8D14() __asm__("fn_7F0A8D14");
    virtual void fn_7F0A8D6C() __asm__("fn_7F0A8D6C");
    virtual void fn_7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual void fn_7F045B0C() __asm__("Unk7F045B0C__10AGameState");
    virtual void fn_7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual void fn_7F0A874C() __asm__("fn_7F0A874C");
    virtual void fn_7F0A87B0() __asm__("fn_7F0A87B0");
    virtual void fn_7F0A8810() __asm__("fn_7F0A8810");
    virtual void fn_7F0A8870() __asm__("fn_7F0A8870");
    virtual void fn_7F0A88D0() __asm__("fn_7F0A88D0");
    virtual void fn_7F0A8930() __asm__("fn_7F0A8930");
    virtual void fn_7F0A89DC() __asm__("fn_7F0A89DC");
    virtual void fn_7F0A8A28() __asm__("fn_7F0A8A28");
    virtual void fn_7F0A897C() __asm__("fn_7F0A897C");
    virtual void fn_7F0A8A74() __asm__("fn_7F0A8A74");
    virtual TINT fn_7F0A8F08() __asm__("fn_7F0A8F08");

    TUINT8 m_aUnk2d0[4];
    AAudioSettingsMenuState *m_pMenuState;
};

TClass *AAudioSettingsMenuState::GetClass() const { return &ms_oClass; }
TObject *AAudioSettingsMenuState::CreateTObject() { return (TObject *)new AAudioSettingsMenuState(); }
TObject *AAudioSettingsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAudioSettingsMenuState(); }
void AAudioSettingsMenuState::InitialiseClass() {}
void AAudioSettingsMenuState::DeinitialiseClass() {}
TClass AAudioSettingsMenuState::ms_oClass("AAudioSettingsMenuState", &ABaseMenuState::ms_oClass, AAudioSettingsMenuState::CreateTObject, AAudioSettingsMenuState::CreateTObjectInPlace,
                       AAudioSettingsMenuState::InitialiseClass, AAudioSettingsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAudioSettingsMenuState), 4);

AAudioSettingsMenuState::~AAudioSettingsMenuState() {}

TDEFINE_CLASS_NORUNTIME(InGameOptionsTrySavingState, SaveLoadSKU, 0x10000, 1);

InGameOptionsTrySavingState::InGameOptionsTrySavingState(AAudioSettingsMenuState *a_pMenu)
    : SaveLoadSKU(lbl_800AD584[0], TTRUE)
{
    m_pMenuState = a_pMenu;
}

void InGameOptionsTrySavingState::Unk7F047444()
{
    TBOOL bFlag = TFALSE;
    TINT iResult = fn_7F0A8F08();
    switch (iResult) {
    case -1:
    case -4:
    case 1:
        bFlag = TTRUE;
        break;
    }
    m_pMenuState->fn_7F047BAC(bFlag);
    fn_7F0A86A8(this);
}

AAudioSettingsMenuState::AAudioSettingsMenuState()
{
    m_p15cc = TNULL;
    m_p15d0 = TNULL;
    m_p15d4 = TNULL;
    m_p15d8 = TNULL;
    m_p15dc = TNULL;
    m_i15e0 = 2;
    m_f15e8 = 0.0f;
    m_f15ec = 0.0f;
    m_f15f0 = 0.0f;
    m_i15f4 = -1;
    m_f15f8 = -1.0f;
    m_i15fc = 0;
    Unk7F047C24();
}

void AAudioSettingsMenuState::Unk7F047C24()
{
    m_i15e0 = fn_7F015FEC();
    m_b15e4 = lbl_800AD584[0]->m_pC->m_ui42f;
    m_f15e8 = fn_7F015E80();
    m_f15ec = fn_7F015EA8();
    m_f15f0 = fn_7F015EDC();
}

void AAudioSettingsMenuState::Unk7F047C80()
{
    fn_7F015F7C(m_i15e0);
    fn_7F0A815C(&lbl_800AD584[0]->m_pC->m_o420, m_b15e4);
    fn_7F015B84(m_f15e8);
    fn_7F015BD8(m_f15ec);
    fn_7F015C48(m_f15f0);
}

