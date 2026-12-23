// Unit 0x7F05AB7C-0x7F05B768: ABonusLevelSucceedTimeMenuState.
#include <new>
#include "toshi/TObject.h"
#include "game/TUnkStateMgr.h"
#include "game/TUnk7F05CF2C.h"
#include "game/PoolBlocks.h"

class TUnk7F008A70 {
public:
    TUINT8 m_aUnk[0x3c];

    void Unk7F008E50(TFLOAT a_fDeltaTime) __asm__("fn_7F008E50");
};

struct TUnkPair {
    TINT m_iUnk0;
    TINT m_iUnk4;
};

struct TUnk7F009830Result {
    TINT m_iUnk0;
    TUnkPair m_oPair;

    void Unk7F009830(TUnk7F008A70 *a_pObj, TINT a_iFlag) __asm__("fn_7F009830");
};

class ABaseMenuState;

class TUnkTextMgr {
public:
    void *Unk7F18ECE0(TINT a_iId) __asm__("fn_7F18ECE0");
};

class TUnkCount {
public:
    TUINT8 m_aUnk[8];
    TINT m_iCount;

    TINT Unk7F0050A8() __asm__("fn_7F0050A8");
};

class TUnkMgr8013558C {
public:
    TUINT8 m_aUnk[4];
    TUnkCount m_oUnk4;
};

class TUnk7F05AB7CItem {
public:
    TUINT8 m_aUnk000[0x4e4];
    TUnk7F05CF2C m_oUnk4E4;
};

class TUnkObj2CD4 {
public:
    TUINT8 m_aUnk[0x54];
};

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("__14ABaseMenuState");
    virtual ~ABaseMenuState();
    virtual void fn_7F045094() __asm__("Unk7F045AF8__14ABaseMenuState");
    virtual void fn_7F04516C() __asm__("Unk7F045AFC__14ABaseMenuState");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("OnUpdate__14ABaseMenuStatef");
    virtual void fn_7F044C28() __asm__("OnInsertion__14ABaseMenuState");
    virtual void fn_7F044C90() __asm__("OnRemoval__14ABaseMenuState");
    virtual void fn_7F045748() __asm__("OnSuspend__10AGameState");
    virtual void fn_7F04568C() __asm__("OnResume__10AGameStateP10AGameState");
    virtual void fn_7F044D04() __asm__("OnActivate__14ABaseMenuState");
    virtual void fn_7F044D98() __asm__("OnDeactivate__14ABaseMenuState");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TBOOL fn_7F045064() __asm__("Unk7F045B0C__14ABaseMenuState");
    virtual TBOOL Unk7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual TINT fn_7F045174() __asm__("Unk7F045174__14ABaseMenuState");

    void Unk7F044C88(TINT a_iUnk) __asm__("Unk7F044C88__14ABaseMenuStatei");

    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x284];
    TINT m_iUnk288;
    TUINT8 m_aUnk28C[0x15cc - 0x28c];
};

class AConfirmationState : public ABaseMenuState {
public:
    AConfirmationState(void *a_pUnk1, void *a_pUnk2, void *a_pUnk3,
                       TINT *a_pResult, TINT a_iMode) __asm__("__18AConfirmationStatePvN21Pii");

    void Unk7F03D2F0(const TUnkPair &a_oPair) __asm__("Unk7F03D2F0__18AConfirmationStateRCQ212TUnk801350987TUnk138");

    TUINT8 m_aUnk15CC[0x1c];
};

class ABonusLevelSucceedTimeMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ABonusLevelSucceedTimeMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);

    TINT m_iUnk15CC;
    TINT m_iUnk15D0;
    TUINT8 m_aUnk15D4[0xc];
    TUnk7F008A70 m_oUnk15E0;
    TUINT8 m_aUnk161C[0x179c - 0x161c];
    TUnk7F05AB7CItem m_aItems[2];
    TUnkObj2CD4 m_oUnk2CD4;
    TINT m_iUnk2D28;
    TINT m_iUnk2D2C;
    TINT m_iUnk2D30;
};

extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnkMgr8013558C *lbl_8013558C __asm__("lbl_8013558C");
extern TUnkTextMgr *lbl_80135774 __asm__("lbl_80135774");

TDEFINE_CLASS_NORUNTIME(ABonusLevelSucceedTimeMenuState, ABaseMenuState, 0x10000, 1);

TBOOL ABonusLevelSucceedTimeMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TINT iState = m_iUnk2D30;
    if (iState == 1) {
        Unk7F044C88(0);
        m_iUnk2D2C = iState;
    } else if (iState == 2) {
        Unk7F044C88(0);
    } else {
        m_oUnk15E0.Unk7F008E50(a_fDeltaTime);
        if (m_iUnk288 == 3) {
            TUnk7F009830Result oResult;
            oResult.Unk7F009830(&m_oUnk15E0, 1);
            TBOOL bSame = (oResult.m_oPair.m_iUnk0 == m_iUnk15CC);
            if (oResult.m_iUnk0 == 1 && bSame == TTRUE) {
                if (m_iUnk2D28 == 1) {
                    AConfirmationState *pState = new (g_apPoolBlocks[0]) AConfirmationState(
                        lbl_80135774->Unk7F18ECE0(0x90),
                        lbl_80135774->Unk7F18ECE0(0x31),
                        lbl_80135774->Unk7F18ECE0(0x32),
                        &m_iUnk2D30, 0);
                    TUnkPair oPair = oResult.m_oPair;
                    pState->Unk7F03D2F0(oPair);
                    lbl_801351C8->fn_7F0460C0(pState);
                } else {
                    Unk7F044C88(0);
                }
            }
            if (lbl_8013558C->m_oUnk4.Unk7F0050A8() > 1) {
                for (TINT i = 0; i < 2; i++) {
                    m_aItems[i].m_oUnk4E4.fn_7F05CF2C();
                }
            }
        }
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}
