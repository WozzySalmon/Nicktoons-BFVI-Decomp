// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATestLevelSelectState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseMenuState : public TObject {
public:
    virtual ~ABaseMenuState();
    static TClass ms_oClass;
};

class ATestLevelSelectState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ATestLevelSelectState();

    ATestLevelSelectState() __asm__("fn_7F0522FC");

    TUINT8 m_aUnk[0x1598];
    TINT m_iUnk159C;
    TUINT8 m_aUnkRest[0x2c];

    void fn_7F0524A0() __asm__("fn_7F0524A0");
};

class ALoadLevelState {
public:
    ALoadLevelState(const TCHAR *a_szName) __asm__("fn_7F040300");

    TUINT8 m_aUnk[0x4f0];
};

class TUnkStateMgr {
public:
    void fn_7F0460C0(ALoadLevelState *a_pState) __asm__("fn_7F0460C0");
};

extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
void fn_7F044DEC(void *a_pState) __asm__("fn_7F044DEC");
void fn_7F044C90(void *a_pState) __asm__("fn_7F044C90");

TClass *ATestLevelSelectState::GetClass() const { return &ms_oClass; }
TObject *ATestLevelSelectState::CreateTObject() { return (TObject *)new ATestLevelSelectState(); }
TObject *ATestLevelSelectState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATestLevelSelectState(); }
void ATestLevelSelectState::InitialiseClass() {}
void ATestLevelSelectState::DeinitialiseClass() {}
TClass ATestLevelSelectState::ms_oClass("ATestLevelSelectState", &ABaseMenuState::ms_oClass, ATestLevelSelectState::CreateTObject, ATestLevelSelectState::CreateTObjectInPlace,
                       ATestLevelSelectState::InitialiseClass, ATestLevelSelectState::DeinitialiseClass, 0x10000,
                       sizeof(ATestLevelSelectState), 4);

void ATestLevelSelectState::fn_7F0524A0()
{
    switch (m_iUnk159C) {
    case 0:
        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) ALoadLevelState("Level1"));
        break;
    case 1:
        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) ALoadLevelState("Testlevel01"));
        break;
    case 2:
        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) ALoadLevelState("Testlevel02"));
        break;
    case 3:
        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) ALoadLevelState("Testlevel03"));
        break;
    case 4:
        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) ALoadLevelState("Testlevel04"));
        break;
    case 5:
        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) ALoadLevelState("Testlevel05"));
        break;
    default:
        fn_7F044DEC(this);
        break;
    }
    fn_7F044C90(this);
}

ATestLevelSelectState::~ATestLevelSelectState() {}
