// Unit 0x7F0492D8-0x7F0499D8: ACountdownState.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/ACountdownState.h"
#include "game/SoundFunctions.h"
#include "game/AAnimatedValueSettings.h"
#include "game/GUIHelpers.h"
#include "game/AGUIText.h"
#include "game/AGUIManager.h"
#include "toshi/T2Locale.h"

TINT TMath_FloorToInt(TFLOAT a_fValue) __asm__("FloorToInt__5TMathf");

TDEFINE_CLASS_NORUNTIME(ACountdownState, AGameState, 0x10000, 1);

ACountdownState::ACountdownState(TFLOAT a_fTime)
    : m_fTime(a_fTime), m_iCount(-1), m_iState(0), m_oText(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText)
{
}

ACountdownState::~ACountdownState() {}

void ACountdownState::OnInsertion()
{
    AAnimatedValueSettings oAnim1 = GetScaleSettings();
    AAnimatedValueSettings oAnim2 = GetFadeSettings();
    GetText().StartScaling(oAnim1, &m_oText);
    GetText().StartFade(oAnim2, &m_oText);
    GetText().SetAnimFlag(AGUIText::ANIMFLAG_Scales, TTRUE);
    GetText().SetAnimFlag(AGUIText::ANIMFLAG_Fades, TTRUE);
    GetText().m_uiAnimFlags |= AGUIText::ANIMFLAG_Animated;
    m_iCount = TMath_FloorToInt(m_fTime + 1.0f);
    ShowCount();
    AGameState::OnInsertion();
}

TBOOL ACountdownState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_fTime -= a_fDeltaTime;
    if (m_fTime < -1.0f)
        return TTRUE;

    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TINT iCount = TMath_FloorToInt(m_fTime + 1.0f);
    if (pData->m_fCountdownScaleTime < (TFLOAT)iCount - m_fTime) {
        if (m_iState == 1) {
            GetText().m_oFade.Reset();
            GetText().PlayFade(TTRUE);
            m_iState = 0;
        }
    }
    if (m_iCount != iCount) {
        m_iCount = iCount;
        ShowCount();
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ACountdownState::OnRemoval()
{
    GetText().RemoveSelf();
    AGameState::OnRemoval();
}

void ACountdownState::OnActivate()
{
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oText);
    AGameState::OnActivate();
}

void ACountdownState::OnDeactivate()
{
    GetText().RemoveSelf();
    AGameState::OnDeactivate();
}

// Shows the count (or, at zero, a text) and starts its animation.
void ACountdownState::ShowCount()
{
    if (m_iCount != 0) {
        PlaySoundEx(11, 0, 1.0f, 0.25f);
        TStringManager::String16Format(m_wszText, 3, TS16_LITERAL("\000%\000d\000"), m_iCount);
    } else {
        PlaySoundEx(12, 0, 1.0f, 0.25f);
        TStringManager::String16Format(m_wszText, 3, TS16_LITERAL("\000%\000s\000"), T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_Go));
    }
    GetText().ShowText(m_wszText, TTRUE);
    SetElementScale(&GetText(), 0.0f);
    GetText().m_oScaling.Reset();
    GetText().PlayScaling(TTRUE);
    GetText().T2GUIElement::SetAlpha(1.0f);
    m_iState = 1;
}

AAnimatedValueSettings ACountdownState::GetScaleSettings()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    AAnimatedValueSettings oAnim;
    oAnim.m_iHasStopValue = 1;
    oAnim.m_iMode = AAnimatedValueSettings::MODE_Up;
    oAnim.m_fMax = pData->m_fCountdownMaxScale;
    oAnim.m_fPeriod = pData->m_fCountdownScaleTime;
    oAnim.m_fMin = 0.0f;
    oAnim.m_fStartValue = 0.0f;
    oAnim.m_fStopValue = pData->m_fCountdownEndScale;
    oAnim.m_iCount = 2;
    return oAnim;
}

AAnimatedValueSettings ACountdownState::GetFadeSettings()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    AAnimatedValueSettings oAnim;
    oAnim.m_fMax = 1.0f;
    oAnim.m_iMode = AAnimatedValueSettings::MODE_Down;
    oAnim.m_fPeriod = pData->m_fCountdownFade;
    oAnim.m_fMin = 0.0f;
    oAnim.m_fStartValue = 1.0f;
    return oAnim;
}

// Inline (only the vtable needs it), so GCC writes it last.
inline TINT ACountdownState::CheckForControllerRemoval()
{
    return TTRUE;
}
