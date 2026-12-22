// Unit 0x7F0492D8-0x7F0499D8: ACountdownState.
#include <new>
#include "toshi/TObject.h"
#include "game/AGameState.h"
#include "game/TUnk7F071B74.h"

struct TUnk7F0492D8Data {
    TUINT8 m_aUnk[0x34];
    TUINT8 m_aUnk34[0x89c]; // 0x34: the text element's font
    TFLOAT m_f8D0;
};

class TUnk7F067140 {
public:
    TUnk7F18BD34 *Unk7F0676B4() __asm__("Unk7F0676B4__12TUnk7F067140");

    TUINT8 m_aUnk[0x58];
    TUnk7F0492D8Data *m_pUnk58;
};

class TUnk7F06F378 {
public:
    void Unk7F06F528();
};

// An animation's 0x20 bytes of parameters.
struct TUnk7F049744Anim {
    TUINT8 m_aUnk[0x20];
};

extern TUnk7F067140 *lbl_80135224 __asm__("lbl_80135224");

TINT fn_7F169F80(TFLOAT a_fValue) __asm__("fn_7F169F80");

class ACountdownState : public AGameState {
    TDECLARE_CLASS();

public:
    ACountdownState(TFLOAT a_fTime);
    virtual ~ACountdownState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT Unk7F045B0C();

    void Unk7F049644() __asm__("fn_7F049644");
    TUnk7F049744Anim Unk7F049744() __asm__("fn_7F049744");
    TUnk7F049744Anim Unk7F04981C() __asm__("fn_7F04981C");

    TFLOAT m_fTime;  // 0x2c
    TINT m_iCount;   // 0x30
    TINT m_iState;   // 0x34
    TWCHAR m_wszText[4]; // 0x38
    TUnk7F071B74 m_oUnk40;

    TUnk7F071B74 &GetUnk40() { return m_oUnk40; }
};

TDEFINE_CLASS_NORUNTIME(ACountdownState, AGameState, 0x10000, 1);

ACountdownState::ACountdownState(TFLOAT a_fTime)
    : m_fTime(a_fTime), m_iCount(-1), m_iState(0), m_oUnk40(lbl_80135224->m_pUnk58->m_aUnk34)
{
}

ACountdownState::~ACountdownState() {}

void ACountdownState::OnInsertion()
{
    TUnk7F049744Anim oAnim1 = Unk7F049744();
    TUnk7F049744Anim oAnim2 = Unk7F04981C();
    GetUnk40().Unk7F072078(&oAnim1, &m_oUnk40);
    GetUnk40().Unk7F072054(&oAnim2, &m_oUnk40);
    GetUnk40().Unk7F071EC4(4, TTRUE);
    GetUnk40().Unk7F071EC4(1, TTRUE);
    GetUnk40().m_uiUnk170 |= 0x20;
    m_iCount = fn_7F169F80(m_fTime + 1.0f);
    Unk7F049644();
    AGameState::OnInsertion();
}

TBOOL ACountdownState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_fTime -= a_fDeltaTime;
    if (!(m_fTime >= -1.0f))
        return TTRUE;

    TUnk7F0492D8Data *pData = lbl_80135224->m_pUnk58;
    TINT iCount = fn_7F169F80(m_fTime + 1.0f);
    if (!(pData->m_f8D0 >= (TFLOAT)iCount - m_fTime)) {
        if (m_iState == 1) {
            ((TUnk7F06F378 *)GetUnk40().m_aUnk80)->Unk7F06F528();
            GetUnk40().Unk7F071E7C(1);
            m_iState = 0;
        }
    }
    if (m_iCount != iCount) {
        m_iCount = iCount;
        Unk7F049644();
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ACountdownState::OnRemoval()
{
    m_oUnk40.ClearUnk0C();
    AGameState::OnRemoval();
}

void ACountdownState::OnActivate()
{
    lbl_80135224->Unk7F0676B4()->Unk7F18BE50(&m_oUnk40);
    AGameState::OnActivate();
}

void ACountdownState::OnDeactivate()
{
    m_oUnk40.ClearUnk0C();
    AGameState::OnDeactivate();
}

TINT ACountdownState::Unk7F045B0C()
{
    return TTRUE;
}
