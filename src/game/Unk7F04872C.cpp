// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AControllerHelpMenuState and ControllerHelpTrySavingState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

struct TUnk8 {
    void *m_pUnk0;
    TINT m_iUnk4;
};

struct TUnk800AD584;
extern TUnk800AD584 *lbl_800AD584 __asm__("lbl_800AD584");

struct TUnk7F005200 {
    TUINT8 m_aUnk[0x138];
    TUnk8 m_oUnk138;
    TINT m_iUnk140;
    TINT m_iUnk144;
};

struct TUnk7F00A754 {
    TUINT8 m_aUnk[0x490];
    TUINT32 m_uiFlags490;
};

struct TUnk7F02EB14 {
    TUINT8 m_aUnk[0x74];
    TINT m_iUnk74;
};

extern TUnk7F005200 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F00A754 *lbl_8013509C __asm__("lbl_8013509C");
extern TUnk7F02EB14 *lbl_80135138 __asm__("lbl_80135138");

TINT fn_7F00AA0C(void *a_pUnk) __asm__("fn_7F00AA0C");
TINT fn_7F00A454(TUnk7F005200 *a_pThis, TINT a_iIndex) __asm__("fn_7F00A454");
TINT fn_7F00D258(TUnk7F00A754 *a_pThis, TUnk8 *a_pUnk) __asm__("fn_7F00D258");

class TUnk7F06B4D4 {
public:
    void Unk7F06BF5C(TBOOL a_bUnk) __asm__("fn_7F06BF5C");
    void Unk7F06B808() __asm__("fn_7F06B808");

    TUINT8 m_aUnk[0x48];
    TUINT32 m_uiFlags;
    TUINT8 m_aUnk4C[0x264 - 0x4c];
};

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();
    static TClass ms_oClass;

    void Unk7F044DEC() __asm__("fn_7F044DEC");
    void Unk7F044C90() __asm__("fn_7F044C90");

    TUINT8 m_aUnk04[0x28];
    TUnk7F06B4D4 m_oUnk2C;
    TUINT8 m_aUnk290[0x130c];
    TINT m_iUnk159C;
    TUINT8 m_aUnk15A0[0x20];
    TINT m_iUnk15C0;
    TINT m_iUnk15C4;
    TINT m_iUnk15C8;
};

class SaveLoadSKU : public TObject {
public:
    SaveLoadSKU(TUnk800AD584 *a_pUnk, TBOOL a_bUnk) __asm__("fn_7F0A83C4");
    virtual ~SaveLoadSKU();
    static TClass ms_oClass;

    TUINT8 m_aUnk[0x2d0];
};

class AControllerHelpMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AControllerHelpMenuState();

    AControllerHelpMenuState() __asm__("fn_7F04888C");

    void Unk7F048BB4() __asm__("fn_7F048BB4");
    void Unk7F048DDC(TBOOL a_bUnk) __asm__("fn_7F048DDC");
    void Unk7F048E54() __asm__("fn_7F048E54");
    TBOOL Unk7F048E9C(TINT a_iValue) __asm__("fn_7F048E9C");
    TBOOL Unk7F048EB0(TINT a_iValue) __asm__("fn_7F048EB0");
    void Unk7F048EDC() __asm__("fn_7F048EDC");
    TINT Unk7F049014() __asm__("fn_7F049014");
    TINT Unk7F049084() __asm__("fn_7F049084");
    void Unk7F048F2C(TINT a_iA, TINT a_iB, TINT a_iC) __asm__("fn_7F048F2C");
    void Unk7F0490E0(TINT a_iValue) __asm__("fn_7F0490E0");

    TINT m_iUnk15CC;
    TINT m_iUnk15D0;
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
