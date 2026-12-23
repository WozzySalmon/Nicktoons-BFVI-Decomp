// Unit 0x7F0492D8-0x7F0499D8: ACountdownState.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AGameState.h"
#include "game/TUnk7F0676F4.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F18EC00.h"

struct TUnk7F0492D8Data {
    TUINT8 m_aUnk[0x34];
    TUINT8 m_aUnk34[0x898]; // 0x34: the text element's font
    TFLOAT m_f8CC;          // 0x8CC: how long the number grows
    TFLOAT m_f8D0;          // 0x8D0: how long it fades
    TFLOAT m_f8D4;
    TFLOAT m_f8D8;
};

class TUnk7F067140 {
public:
    TUnk7F18BD34 *Unk7F0676B4() __asm__("Unk7F0676B4__12TUnk7F067140");

    TUINT8 m_aUnk[0x58];
    TUnk7F0492D8Data *m_pUnk58;
};

class TUnk7F070970 {
public:
    void Unk7F070B08() __asm__("fn_7F070B08");
};

class TUnk7F06F378 {
public:
    void Unk7F06F528();
};

extern TUnk7F067140 *lbl_80135224 __asm__("lbl_80135224");

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");

void fn_7F015A64(TINT a_iArg1, TINT a_iArg2, TFLOAT a_fArg3, TFLOAT a_fArg4) __asm__("fn_7F015A64");
TINT fn_7F169F80(TFLOAT a_fValue) __asm__("FloorToInt__5TMathf");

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
    TUnk7F0676F4 Unk7F049744() __asm__("fn_7F049744");
    TUnk7F0676F4 Unk7F04981C() __asm__("fn_7F04981C");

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
    TUnk7F0676F4 oAnim1 = Unk7F049744();
    TUnk7F0676F4 oAnim2 = Unk7F04981C();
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

// Shows the count (or, at zero, a text) and starts its animation.
void ACountdownState::Unk7F049644()
{
    if (m_iCount != 0) {
        fn_7F015A64(11, 0, 1.0f, 0.25f);
        TStringManager::String16Format(m_wszText, 3, TS16_LITERAL("\000%\000d\000"), m_iCount);
    } else {
        fn_7F015A64(12, 0, 1.0f, 0.25f);
        TStringManager::String16Format(m_wszText, 3, TS16_LITERAL("\000%\000s\000"), lbl_80135774->Unk7F18ECE0(0x84));
    }
    GetUnk40().Unk7F071E48(m_wszText, TTRUE);
    GetUnk40().Unk7F066BF0(0.0f);
    ((TUnk7F070970 *)m_oUnk40.m_aUnkF8)->Unk7F070B08();
    GetUnk40().Unk7F071EA0(TTRUE);
    GetUnk40().TUnk7F18BD34::Unk7F18C67C(1.0f);
    m_iState = 1;
}

TUnk7F0676F4 ACountdownState::Unk7F049744()
{
    TUnk7F0492D8Data *pData = lbl_80135224->m_pUnk58;
    TUnk7F0676F4 oAnim;
    oAnim.m_iUnk0C = 1;
    oAnim.m_iUnk18 = 0;
    oAnim.m_fUnk00 = pData->m_f8D4;
    oAnim.m_fUnk14 = pData->m_f8D0;
    oAnim.m_fUnk04 = 0.0f;
    oAnim.m_fUnk10 = 0.0f;
    oAnim.m_fUnk08 = pData->m_f8D8;
    oAnim.m_iUnk1C = 2;
    return oAnim;
}

TUnk7F0676F4 ACountdownState::Unk7F04981C()
{
    TUnk7F0492D8Data *pData = lbl_80135224->m_pUnk58;
    TUnk7F0676F4 oAnim;
    oAnim.m_fUnk00 = 1.0f;
    oAnim.m_iUnk18 = 1;
    oAnim.m_fUnk14 = pData->m_f8CC;
    oAnim.m_fUnk04 = 0.0f;
    oAnim.m_fUnk10 = 1.0f;
    return oAnim;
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
