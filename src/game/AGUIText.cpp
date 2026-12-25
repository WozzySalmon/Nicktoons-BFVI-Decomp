// A text that can fade and change its size.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/AFontManager.h"
#include "game/GUIHelpers.h"
#include "game/AGUIText.h"
#include "game/AGUIManager.h"

AGUIText::AGUIText()
{
    m_uiAnimFlags = 0;
    m_pStyle = &AGUIManager::ms_pSingleton->m_pData->m_oDefaultText;
    ApplyStyle();
    SetColour(PackColour(m_pStyle->m_afColour[0], m_pStyle->m_afColour[1], m_pStyle->m_afColour[2], 1.0f));
}

AGUIText::AGUIText(const AGUITextStyle *a_pStyle)
{
    m_uiAnimFlags = 0;
    m_pStyle = a_pStyle;
    ApplyStyle();
    SetColour(PackColour(m_pStyle->m_afColour[0], m_pStyle->m_afColour[1], m_pStyle->m_afColour[2], 1.0f));
}

AGUIText::~AGUIText()
{
}

void AGUIText::ApplyStyle()
{
    T2GUIFont *pFont = AFontManager::GetFont(m_pStyle->m_iFont);
    TFLOAT fWidth, fHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fWidth, fHeight);
    if (m_pStyle->m_fWidth == -1.0f)
        SetFont(pFont, GetLongestLineWidth(m_wszText, pFont, fWidth * 0.85f, m_pStyle->m_fScale));
    else
        SetFont(pFont, m_pStyle->m_fWidth * fWidth);
    SetScale(m_pStyle->m_fScale);
}

void AGUIText::ShowText(const TWCHAR *a_wszText, TBOOL a_bApplyStyle)
{
    SetText(a_wszText);
    if (a_bApplyStyle == TTRUE)
        ApplyStyle();
}

void AGUIText::PlayFade(TBOOL a_bPlaying)
{
    m_oFade.SetPlaying(a_bPlaying);
}

void AGUIText::PlayScaling(TBOOL a_bPlaying)
{
    m_oScaling.SetPlaying(a_bPlaying);
}

void AGUIText::SetAnimFlag(TUINT32 a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiAnimFlags |= a_uiFlag;
    else
        m_uiAnimFlags &= ~a_uiFlag;
}

void AGUIText::Tick(TFLOAT a_fDeltaTime)
{
    if (HasAnimFlag(ANIMFLAG_Animated)) {
        if (HasAnimFlag(ANIMFLAG_Fades))
            m_oFade.Update(a_fDeltaTime);
        if (HasAnimFlag(ANIMFLAG_Scales))
            m_oScaling.Update(a_fDeltaTime);
    }
    T2GUITextBox::Tick(a_fDeltaTime);
}

void AGUIText::SetStyle(const AGUITextStyle *a_pStyle)
{
    m_pStyle = a_pStyle;
    ApplyStyle();
}

void AGUIText::ResetColour()
{
    SetColour(PackColour(m_pStyle->m_afColour[0], m_pStyle->m_afColour[1], m_pStyle->m_afColour[2], 1.0f));
}

void AGUIText::StartFade(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oFade.Start(a_rcSettings, a_pElement);
}

void AGUIText::StartScaling(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oScaling.Start(a_rcSettings, a_pElement);
}
