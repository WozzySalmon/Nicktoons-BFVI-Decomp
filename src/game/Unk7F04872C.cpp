// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AControllerHelpMenuState and ControllerHelpTrySavingState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"

struct TUnk8 {
    void *GetPointer() const { return m_pUnk0; }
    TINT GetValue() const { return m_iUnk4; }

    void *m_pUnk0;
    TINT m_iUnk4;
};

struct TUnk800AD584;
extern TUnk800AD584 *lbl_800AD584 __asm__("lbl_800AD584");

struct TUnk7F005200Pair {
    TINT m_iUnk00;
    TINT m_iUnk04;
};

struct TUnk7F005200 {
    TUINT8 m_aUnk00[0x4];
    TUnk7F005200Pair m_aPairs04[2];
    TUINT8 m_aUnk14[0x138 - 0x14];
    TUnk8 m_oUnk138;
    TINT m_iUnk140;
    TINT m_iUnk144;

    void Unk7F00A3E4(TINT a_iValue) __asm__("fn_7F00A3E4");
    TUnk7F005200Pair *Unk7F00A484(TINT a_iId) __asm__("fn_7F00A484");
    TINT Unk7F00A454(TINT a_iIndex) __asm__("Unk7F00A454__12TUnk80135098i");
};

struct TUnk7F00A754 {
    TUINT8 m_aUnk[0x490];
    TUINT32 m_uiFlags490;

    void Unk7F00D180(TINT a_iA) __asm__("fn_7F00D180");
    TINT Unk7F00D258(TUnk8 *a_pKey) __asm__("fn_7F00D258");
    void Unk7F00D2D4(TINT a_iA, TUnk8 *a_pKey) __asm__("fn_7F00D2D4");
    void Unk7F00CE40(TINT a_iA, TINT a_iB, TINT a_iC, TINT a_iD, TINT a_iE) __asm__("fn_7F00CE40");
};

struct TUnk7F02EB14 {
    TUINT8 m_aUnk[0x74];
    TINT m_iUnk74;
};

class TUnk7F10E30CEntry {
public:
    void Unk7F0FECA8(TINT a_iValue) __asm__("fn_7F0FECA8");

    TUINT8 m_aUnk[0x120];
    TINT m_iUnk120;
    TINT m_iUnk124;
};

class TUnk7F10E30CManager {
public:
    TUnk7F10E30CEntry *Unk7F10E30C(TUnk8 *a_pKey) __asm__("fn_7F10E30C");
};

class TUnk801351C8 {
public:
    void Unk7F0460C0(void *a_pState) __asm__("fn_7F0460C0");
};

extern TUnk7F005200 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F00A754 *lbl_8013509C __asm__("lbl_8013509C");
extern TUnk7F10E30CManager *lbl_8013558C __asm__("lbl_8013558C");
extern TUnk801351C8 *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk7F02EB14 *lbl_80135138 __asm__("lbl_80135138");

TINT fn_7F00AA0C(void *a_pUnk) __asm__("fn_7F00AA0C");

class TUnk7F18EC00 {
public:
    const TWCHAR *Unk7F18ECE0(TINT a_iIndex) __asm__("fn_7F18ECE0");
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");

struct TUnk7F04872CRes {
    TUINT8 m_aUnk00[0x34];
    TUINT8 m_aUnk34[0x1e4 - 0x34];
    TUINT8 m_aUnk1E4[0x33c - 0x1e4];
    TUINT8 m_aUnk33C[0x374 - 0x33c];
    TUINT8 m_aUnk374[0x3ec - 0x374];
    TUINT8 m_aUnk3EC[0x590 - 0x3ec];
    TUINT8 m_aUnk590[4];
};

struct TUnk7F04872CResGlobal {
    TUINT8 m_aUnk00[0x58];
    TUnk7F04872CRes *m_pUnk58;
};

extern TUnk7F04872CResGlobal *lbl_80135224 __asm__("lbl_80135224");

class TUnk7F06ListItem;

class TUnk7F06Slider {
public:
    void Unk7F06B25C(TINT a_iValue) __asm__("fn_7F06B25C");

    TUINT8 m_aUnk[0x64];
};

class TUnk7F06B4D4 {
public:
    void Unk7F06BA6C(const TWCHAR *a_pText, void *a_pArg) __asm__("fn_7F06BA6C");
    TUnk7F06ListItem *Unk7F06BB7C(const TWCHAR *a_pText, TBOOL a_bFlag, void *a_pArg1, void *a_pArg2) __asm__("fn_7F06BB7C");
    void Unk7F06BF5C(TBOOL a_bUnk) __asm__("fn_7F06BF5C");
    void Unk7F06B808() __asm__("fn_7F06B808");
    void Unk7F06C580(void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06C580");
    void Unk7F06BD38(TINT a_iArg) __asm__("fn_7F06BD38");
    TBOOL Unk7F06CBE0() __asm__("fn_7F06CBE0");
    void Unk7F06C534() __asm__("fn_7F06C534");
    void Hide() { m_uiFlags &= ~1u; }
    TINT GetUnk140() const { return m_iUnk140; }

    TUINT8 m_aUnk[0x48];
    TUINT32 m_uiFlags;
    TUINT8 m_aUnk4C[0x140 - 0x4c];
    TINT m_iUnk140;
    TUINT8 m_aUnk144[0x264 - 0x144];
};

class TUnk7F008A70 {
public:
    void Unk7F008E50(TFLOAT a_fDeltaTime) __asm__("fn_7F008E50");
    TINT Unk7F0097D0(TINT a_iArg) __asm__("fn_7F0097D0");

    TUINT8 m_aUnk[0x20];
};

class TUnk7F06ListItem {
public:
    TINT GetCurrent() const { return m_pItems[m_iIndex]; }
    void Unk7F06E0F8(const TWCHAR *a_pText1, const TWCHAR *a_pText2, TBOOL a_bFlag) __asm__("fn_7F06E0F8");
    void Unk7F06E0A4(const TWCHAR *a_pText, TBOOL a_bFlag) __asm__("fn_7F06E0A4");

    TUINT8 m_aUnk00[0x4bc];
    TUnk7F06Slider m_oUnk4BC;
    TINT *m_pItems;
    TUINT8 m_aUnk524[0x870 - 0x524];
    TINT m_iIndex;
    TINT m_iUnk874;
};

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
    virtual TINT Unk7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual TINT Unk7F045174() __asm__("fn_7F045174");

    void Unk7F044DEC() __asm__("fn_7F044DEC");
    TBOOL Unk7F0453F4(TFLOAT a_fDeltaTime) __asm__("fn_7F0453F4");

    TUINT8 m_aUnk04[0x28];
    TUnk7F06B4D4 m_oUnk2C;
    TUINT8 m_aUnk290[0x130c];
    TINT m_iUnk159C;
    TUnk7F008A70 m_oUnk15A0;
    TINT m_iUnk15C0;
    TINT m_iUnk15C4;
    TINT m_iUnk15C8;
};

class SaveLoadSKU : public TObject {
public:
    SaveLoadSKU(TUnk800AD584 *a_pUnk, TBOOL a_bUnk) __asm__("fn_7F0A83C4");
    virtual ~SaveLoadSKU();
    static TClass ms_oClass;

    virtual void Unk3() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk4() __asm__("Unk7F045AFC__10AGameState");
    virtual void OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0A8AC0");
    virtual void OnInsertion() __asm__("fn_7F0A8688");
    virtual void OnRemoval() __asm__("fn_7F0A86A8");
    virtual void Unk8() __asm__("fn_7F045748");
    virtual void Unk9() __asm__("fn_7F04568C");
    virtual void Unk10() __asm__("fn_7F0A8D14");
    virtual void Unk11() __asm__("fn_7F0A8D6C");
    virtual void Unk12() __asm__("Unk7F045B04__10AGameState");
    virtual void Unk13() __asm__("Unk7F045B0C__10AGameState");
    virtual void Unk14() __asm__("Unk7F045B14__10AGameState");
    virtual void Unk15() __asm__("fn_7F0A874C");
    virtual void Unk16() __asm__("fn_7F0A87B0");
    virtual void Unk17() __asm__("fn_7F0A8810");
    virtual void Unk18() __asm__("fn_7F0A8870");
    virtual void Unk19() __asm__("fn_7F0A88D0");
    virtual void Unk20() __asm__("fn_7F0A8930");
    virtual void Unk21() __asm__("fn_7F0A89DC");
    virtual void Unk22() __asm__("fn_7F0A8A28");
    virtual void Unk23() __asm__("fn_7F0A897C");
    virtual void Unk24() __asm__("fn_7F0A8A74");
    virtual TINT Unk35() __asm__("fn_7F0A8F08");

    TUINT8 m_aUnk[0x2d0];
};

class AControllerHelpMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AControllerHelpMenuState();

    AControllerHelpMenuState() __asm__("fn_7F04888C");

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F048C10");
    virtual void OnInsertion();
    virtual void OnRemoval() __asm__("fn_7F048BB4");

    void Unk7F048DDC(TBOOL a_bUnk) __asm__("fn_7F048DDC");
    void Unk7F048E54() __asm__("fn_7F048E54");
    TBOOL Unk7F048E9C(TINT a_iValue) __asm__("fn_7F048E9C");
    TBOOL Unk7F048EB0(TINT a_iValue) __asm__("fn_7F048EB0");
    void Unk7F048EDC() __asm__("fn_7F048EDC");
    TINT Unk7F049014() __asm__("fn_7F049014");
    TINT Unk7F049084() __asm__("fn_7F049084");
    void Unk7F048F2C(TINT a_iA, TINT a_iB, TINT a_iC) __asm__("fn_7F048F2C");
    void Unk7F0490E0(TINT a_iValue) __asm__("fn_7F0490E0");

    TUnk7F06ListItem *m_pUnk15CC;
    TUnk7F06ListItem *m_pUnk15D0;
    TINT m_iUnk15D4;
    TINT m_iUnk15D8;
    TINT m_iUnk15DC;
    TWCHAR m_awsz15E0[0x80];
    TWCHAR m_awsz16E0[0x80];
};

class ControllerHelpTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ControllerHelpTrySavingState(AControllerHelpMenuState *a_pMenu) __asm__("fn_7F0487C0");
    virtual ~ControllerHelpTrySavingState() {};
    virtual void OnRemoval() __asm__("fn_7F048810");

    AControllerHelpMenuState *m_pMenu;
};

TClass *AControllerHelpMenuState::GetClass() const { return &ms_oClass; }
TObject *AControllerHelpMenuState::CreateTObject() { return (TObject *)new AControllerHelpMenuState(); }
TObject *AControllerHelpMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AControllerHelpMenuState(); }
void AControllerHelpMenuState::InitialiseClass() {}
void AControllerHelpMenuState::DeinitialiseClass() {}
TClass AControllerHelpMenuState::ms_oClass("AControllerHelpMenuState", &ABaseMenuState::ms_oClass, AControllerHelpMenuState::CreateTObject, AControllerHelpMenuState::CreateTObjectInPlace,
                       AControllerHelpMenuState::InitialiseClass, AControllerHelpMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AControllerHelpMenuState), 4);

AControllerHelpMenuState::~AControllerHelpMenuState() {}

TDEFINE_CLASS_NORUNTIME(ControllerHelpTrySavingState, SaveLoadSKU, 0x10000, 1);

void AControllerHelpMenuState::OnInsertion()
{
    const TWCHAR *pText;
    if (Unk7F045174() == 8) {
        pText = lbl_80135774->Unk7F18ECE0(0x21b);
        TINT iIndex = fn_7F00AA0C(lbl_80135098->m_oUnk138.GetPointer());
        TStringManager::String16Format(m_awsz15E0, 0x80, lbl_80135774->Unk7F18ECE0(0x21e), iIndex + 1);
        TStringManager::String16Format(m_awsz16E0, 0x80, lbl_80135774->Unk7F18ECE0(0x21d), iIndex + 1);
    } else {
        pText = lbl_80135774->Unk7F18ECE0(0x21b);
        TStringManager::String16Copy(m_awsz15E0, lbl_80135774->Unk7F18ECE0(0x21f), 0x80);
        TStringManager::String16Copy(m_awsz16E0, lbl_80135774->Unk7F18ECE0(0x21c), 0x80);
    }

    const TWCHAR *apText[4];
    apText[0] = lbl_80135774->Unk7F18ECE0(0x217);
    apText[1] = lbl_80135774->Unk7F18ECE0(0x218);
    apText[2] = lbl_80135774->Unk7F18ECE0(0x219);
    apText[3] = lbl_80135774->Unk7F18ECE0(0x21a);
    const TWCHAR *pText4 = lbl_80135774->Unk7F18ECE0(0x42);
    const TWCHAR *pText5 = lbl_80135774->Unk7F18ECE0(0x3f);

    m_oUnk2C.Unk7F06BA6C(pText, &lbl_80135224->m_pUnk58->m_aUnk34);
    m_pUnk15CC = m_oUnk2C.Unk7F06BB7C(m_awsz15E0, TTRUE,
                                      &lbl_80135224->m_pUnk58->m_aUnk1E4,
                                      &lbl_80135224->m_pUnk58->m_aUnk33C);
    m_pUnk15CC->Unk7F06E0F8(apText[0], apText[1], TTRUE);
    m_pUnk15CC->Unk7F06E0F8(apText[2], apText[3], TTRUE);
    TINT iValue = Unk7F049084();
    m_pUnk15CC->m_oUnk4BC.Unk7F06B25C(iValue);
    m_pUnk15D0 = m_oUnk2C.Unk7F06BB7C(m_awsz16E0, TTRUE,
                                      &lbl_80135224->m_pUnk58->m_aUnk1E4,
                                      &lbl_80135224->m_pUnk58->m_aUnk33C);
    m_pUnk15D0->Unk7F06E0A4(pText4, TTRUE);
    m_pUnk15D0->Unk7F06E0A4(pText5, TTRUE);
    TINT iValue2 = Unk7F048E9C(Unk7F049014());
    m_pUnk15D0->m_oUnk4BC.Unk7F06B25C(iValue2);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374,
                         &lbl_80135224->m_pUnk58->m_aUnk3EC,
                         &lbl_80135224->m_pUnk58->m_aUnk590);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AControllerHelpMenuState::Unk7F048E54()
{
    m_iUnk15D4 = Unk7F049084();
    m_iUnk15D8 = Unk7F048E9C(Unk7F049014());
}

TBOOL AControllerHelpMenuState::Unk7F048E9C(TINT a_iValue)
{
    if (a_iValue == 1)
        return TFALSE;
    return TTRUE;
}

void AControllerHelpMenuState::Unk7F048EDC()
{
    Unk7F048F2C(Unk7F048EB0(m_iUnk15D8), TFALSE, 4);
    Unk7F0490E0(m_iUnk15D4);
}

void ControllerHelpTrySavingState::OnRemoval()
{
    TBOOL bFlag = TFALSE;
    TINT iResult = Unk35();
    switch (iResult) {
    case -1:
    case -4:
    case 1:
        bFlag = TTRUE;
        break;
    }
    m_pMenu->Unk7F048DDC(bFlag);
    SaveLoadSKU::OnRemoval();
}

void AControllerHelpMenuState::Unk7F0490E0(TINT a_iValue)
{
    TUnk7F005200 *pGlobal = lbl_80135098;
    TUnk8 oKey = pGlobal->m_oUnk138;
    TBOOL bHasKey = oKey.GetPointer() != TNULL;
    if (!bHasKey) {
        pGlobal->Unk7F00A3E4(a_iValue);
    } else {
        TUnk7F10E30CEntry *pEntry = lbl_8013558C->Unk7F10E30C(&oKey);
        pEntry->Unk7F0FECA8(a_iValue);
    }
}

void AControllerHelpMenuState::Unk7F048F2C(TINT a_iA, TINT a_iB, TINT a_iC)
{
    TUnk8 oKey = lbl_80135098->m_oUnk138;
    TUnk7F00A754 *pUnk = lbl_8013509C;
    TBOOL bHasKey = oKey.GetPointer() != TNULL;
    if (!bHasKey) {
        pUnk->Unk7F00D180(a_iA);
        if (a_iA == 1 && a_iB == 1 && a_iC != 4)
            pUnk->Unk7F00CE40(a_iC, 7, -1, 0, 0);
    } else {
        pUnk->Unk7F00D2D4(a_iA, &oKey);
        if (a_iA == 1 && a_iB == 1)
            pUnk->Unk7F00CE40(oKey.GetValue(), 7, -1, 0, 0);
    }
}

TBOOL AControllerHelpMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15DC == 1)
        return TTRUE;
    TINT iCurrent = m_pUnk15CC->GetCurrent();
    if (Unk7F049084() != iCurrent)
        Unk7F0490E0(iCurrent);
    TINT iCurrent2 = m_pUnk15D0->GetCurrent();
    if (Unk7F048E9C(Unk7F049014()) != iCurrent2) {
        TUnk7F005200Pair *pPair = lbl_80135098->Unk7F00A484(m_pUnk15D0->m_iUnk874);
        Unk7F048F2C(Unk7F048EB0(iCurrent2), TTRUE, pPair->m_iUnk04);
    }
    if (m_oUnk2C.Unk7F06CBE0() == 1)
        m_iUnk159C = m_oUnk2C.GetUnk140();
    if (m_iUnk159C > -1) {
        if (Unk7F045174() == 8)
            return TTRUE;
        m_oUnk2C.Hide();
        m_oUnk2C.Unk7F06BF5C(TFALSE);
        ControllerHelpTrySavingState *pState = new ControllerHelpTrySavingState(this);
        pState->Unk16();
        lbl_801351C8->Unk7F0460C0(pState);
        return TFALSE;
    }
    m_oUnk15A0.Unk7F008E50(a_fDeltaTime);
    if (m_iUnk15C0 == 0 && m_oUnk15A0.Unk7F0097D0(0) != 0) {
        m_oUnk2C.Unk7F06C534();
        return TTRUE;
    }
    return Unk7F0453F4(a_fDeltaTime);
}
