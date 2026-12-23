// Unit 0x7F0492D8-0x7F0499D8: ACountdownState.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AGameState.h"
#include "game/TUnk7F0676F4.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk80135224.h"
#include "toshi/T2Locale.h"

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
    : m_fTime(a_fTime), m_iCount(-1), m_iState(0), m_oUnk40(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34)
{
}

ACountdownState::~ACountdownState() {}

void ACountdownState::OnInsertion()
{
    TUnk7F0676F4 oAnim1 = Unk7F049744();
    TUnk7F0676F4 oAnim2 = Unk7F04981C();
    GetUnk40().StartScaling(oAnim1, &m_oUnk40);
    GetUnk40().StartFade(oAnim2, &m_oUnk40);
    GetUnk40().SetFlag170(TUnk7F071B74::FLAG170_Scales, TTRUE);
    GetUnk40().SetFlag170(TUnk7F071B74::FLAG170_Fades, TTRUE);
    GetUnk40().m_uiFlags170 |= TUnk7F071B74::FLAG170_Animated;
    m_iCount = fn_7F169F80(m_fTime + 1.0f);
    Unk7F049644();
    AGameState::OnInsertion();
}

TBOOL ACountdownState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_fTime -= a_fDeltaTime;
    if (m_fTime < -1.0f)
        return TTRUE;

    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TINT iCount = fn_7F169F80(m_fTime + 1.0f);
    if (pData->m_fUnk8D0 < (TFLOAT)iCount - m_fTime) {
        if (m_iState == 1) {
            GetUnk40().m_oFade.Reset();
            GetUnk40().PlayFade(TTRUE);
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
        TStringManager::String16Format(m_wszText, 3, TS16_LITERAL("\000%\000s\000"), T2Locale::ms_pSingleton->GetString(0x84));
    }
    GetUnk40().ShowText(m_wszText, TTRUE);
    SetElementScale(&GetUnk40(), 0.0f);
    m_oUnk40.m_oScaling.Reset();
    GetUnk40().PlayScaling(TTRUE);
    GetUnk40().TUnk7F18BD34::SetAlpha(1.0f);
    m_iState = 1;
}

TUnk7F0676F4 ACountdownState::Unk7F049744()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TUnk7F0676F4 oAnim;
    oAnim.m_iUnk0C = 1;
    oAnim.m_iUnk18 = 0;
    oAnim.m_fUnk00 = pData->m_fUnk8D4;
    oAnim.m_fUnk14 = pData->m_fUnk8D0;
    oAnim.m_fUnk04 = 0.0f;
    oAnim.m_fUnk10 = 0.0f;
    oAnim.m_fUnk08 = pData->m_fUnk8D8;
    oAnim.m_iUnk1C = 2;
    return oAnim;
}

TUnk7F0676F4 ACountdownState::Unk7F04981C()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TUnk7F0676F4 oAnim;
    oAnim.m_fUnk00 = 1.0f;
    oAnim.m_iUnk18 = 1;
    oAnim.m_fUnk14 = pData->m_fUnk8CC;
    oAnim.m_fUnk04 = 0.0f;
    oAnim.m_fUnk10 = 1.0f;
    return oAnim;
}

void ACountdownState::OnRemoval()
{
    m_oUnk40.RemoveSelf();
    AGameState::OnRemoval();
}

void ACountdownState::OnActivate()
{
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(&m_oUnk40);
    AGameState::OnActivate();
}

void ACountdownState::OnDeactivate()
{
    m_oUnk40.RemoveSelf();
    AGameState::OnDeactivate();
}

TINT ACountdownState::Unk7F045B0C()
{
    return TTRUE;
}
