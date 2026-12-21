// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACountdownState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGameState : public TObject {
public:
    AGameState() __asm__("fn_7F045304");
    virtual ~AGameState();
    virtual void Unk7F045AF8() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk7F045AFC() __asm__("Unk7F045AFC__10AGameState");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0453F4");
    virtual void OnInsertion() __asm__("fn_7F045518");
    virtual void OnRemoval() __asm__("fn_7F0455CC");
    virtual void Unk7F045748() __asm__("fn_7F045748");
    virtual void OnResume(AGameState *a_pPrev) __asm__("fn_7F04568C");
    virtual void OnActivate() __asm__("fn_7F045820");
    virtual void OnDeactivate() __asm__("fn_7F0458D4");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TINT Unk7F045B0C() __asm__("Unk7F045B0C__10AGameState");
    virtual TINT Unk7F045B14() __asm__("Unk7F045B14__10AGameState");
    static TClass ms_oClass;
    TUINT8 m_aUnk[0x28];
};

struct TUnk7F0492D8Data {
    TUINT8 m_aUnk[0x8d0];
    TFLOAT m_f8D0;
};

struct TUnk7F0492D8Global {
    TUINT8 m_aUnk[0x58];
    TUnk7F0492D8Data *m_pUnk58;
};

struct TUnk7F0492D8C0 {
    TUINT8 m_aUnk[0xf4];
    void fn_7F06F528() __asm__("Unk7F06F528__12TUnk7F06F378");
};

struct TUnk7F0492D8Big {
    TUINT8 m_aUnk[0x80];
    TUnk7F0492D8C0 m_oUnkC0;
    void fn_7F071E7C(TINT a_iFlag) __asm__("fn_7F071E7C");
};

extern TUnk7F0492D8Global *lbl_80135224 __asm__("lbl_80135224");

TINT fn_7F169F80(TFLOAT a_fValue) __asm__("fn_7F169F80");

class ACountdownState : public AGameState {
    TDECLARE_CLASS();

public:
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    void fn_7F049644() __asm__("fn_7F049644");

    TFLOAT m_fTime;  // 0x2c
    TINT m_iCount;   // 0x30
    TINT m_iState;   // 0x34
    TUINT8 m_aUnk38[8];
    TUnk7F0492D8Big m_oUnk40;

    TUnk7F0492D8Big &GetUnk40() { return m_oUnk40; }
};

TDEFINE_CLASS_NORUNTIME(ACountdownState, AGameState, 0x10000, 1);

TBOOL ACountdownState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_fTime -= a_fDeltaTime;
    if (!(m_fTime >= -1.0f))
        return TTRUE;

    TUnk7F0492D8Data *pData = lbl_80135224->m_pUnk58;
    TINT iCount = fn_7F169F80(m_fTime + 1.0f);
    if (!(pData->m_f8D0 >= (TFLOAT)iCount - m_fTime)) {
        if (m_iState == 1) {
            GetUnk40().m_oUnkC0.fn_7F06F528();
            GetUnk40().fn_7F071E7C(1);
            m_iState = 0;
        }
    }
    if (m_iCount != iCount) {
        m_iCount = iCount;
        fn_7F049644();
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}
