// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABonusLevelResultsMenuState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TUnk7F008A70 {
public:
    TUINT8 m_aUnk[0x20];

    void fn_7F008E50(TFLOAT a_fDeltaTime) __asm__("fn_7F008E50");
    TINT fn_7F0097D0(TINT a_iArg) __asm__("fn_7F0097D0");
};

class TUnk7F05CF2C {
public:
    void fn_7F05CF2C() __asm__("fn_7F05CF2C");

    TUINT8 m_aUnk[0x5b8];
};

class TUnk7F05A1608 {
public:
    TUINT8 m_aUnk180[0x180];
    TUnk7F05CF2C m_oUnk180;
};

class TUnk7F18BD34 {
public:
    TUINT8 m_aUnk[0x54];
};

class ABaseMenuState {
    TDECLARE_CLASS();

public:
    TBOOL fn_7F044B78(TFLOAT a_fDeltaTime) __asm__("fn_7F044B78");
    void fn_7F044C88(TINT a_iState) __asm__("fn_7F044C88");

    TUINT8 m_aUnk04[0x288];
    TINT m_iUnk288;
    TUINT8 m_aUnk28C[0x15cc - 0x28c - 4];
};

class AConfirmationState : public ABaseMenuState {
public:
    AConfirmationState(void *a_pArg1, void *a_pArg2, void *a_pArg3, TINT *a_pState,
                       TBOOL a_bFlag) __asm__("__18AConfirmationStatePvN21Pii");

    void *m_pUnk15CC;
    void *m_pUnk15D0;
    void *m_pUnk15D4;
    void *m_pUnk15D8;
    TUINT32 m_uiUnk15DC;
    TINT m_iUnk15E0;
    TINT m_iUnk15E4;
};

class TUnkStateMgr {
public:
    void fn_7F0460C0(void *a_pState) __asm__("fn_7F0460C0");
};

class TUnkResMgr {
public:
    void *fn_7F18ECE0(TINT a_iId) __asm__("fn_7F18ECE0");
};

extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnkResMgr *lbl_80135774 __asm__("lbl_80135774");

class ABonusLevelResultsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    TBOOL Unk7F044B78(TFLOAT a_fDeltaTime);

    TUINT8 m_aUnk15CC[0xc];
    TUnk7F008A70 m_oDisplay;
    void *m_apUnk15F8[4];
    TUnk7F05A1608 m_aUnk1608[2];
    TUnk7F18BD34 m_oUnk2478;
    TINT m_iUnk24CC;
    TINT m_iUnk24D0;
};

TDEFINE_CLASS_NORUNTIME(ABonusLevelResultsMenuState, ABaseMenuState, 0x10000, 1);

TBOOL ABonusLevelResultsMenuState::Unk7F044B78(TFLOAT a_fDeltaTime)
{
    TINT iState = m_iUnk24D0;
    if (iState == 1) {
        fn_7F044C88(0);
        m_iUnk24CC = iState;
    } else if (iState == 2) {
        fn_7F044C88(0);
    } else {
        m_oDisplay.fn_7F008E50(a_fDeltaTime);
        if (m_iUnk288 == 3) {
            if (m_oDisplay.fn_7F0097D0(1) == 1) {
                AConfirmationState *pState =
                    new (lbl_801361A0) AConfirmationState(
                        lbl_80135774->fn_7F18ECE0(0x90),
                        lbl_80135774->fn_7F18ECE0(0x31),
                        lbl_80135774->fn_7F18ECE0(0x32),
                        &m_iUnk24D0, 0);
                lbl_801351C8->fn_7F0460C0(pState);
            }
            for (TINT i = 0; i < 2; i++)
                m_aUnk1608[i].m_oUnk180.fn_7F05CF2C();
        }
    }
    return ABaseMenuState::fn_7F044B78(a_fDeltaTime);
}
