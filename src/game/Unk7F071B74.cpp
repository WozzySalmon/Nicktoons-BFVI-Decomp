// A text that can fade and change its size.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0664BC.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk80135224.h"

// A removed function; only its number is left.
static TSTRIPPED TFLOAT TUnk7F071B74_Stripped() { return 0.0f; }

TUnk7F071B74::TUnk7F071B74()
{
    m_uiFlags170 = 0;
    m_pStyle = &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk04;
    ApplyStyle();
    SetColour(PackColour(m_pStyle->m_afColour[0], m_pStyle->m_afColour[1], m_pStyle->m_afColour[2], 1.0f));
}

TUnk7F071B74::TUnk7F071B74(const TUnk7F071B74Style *a_pStyle)
{
    m_uiFlags170 = 0;
    m_pStyle = a_pStyle;
    ApplyStyle();
    SetColour(PackColour(m_pStyle->m_afColour[0], m_pStyle->m_afColour[1], m_pStyle->m_afColour[2], 1.0f));
}

TUnk7F071B74::~TUnk7F071B74()
{
}

void TUnk7F071B74::ApplyStyle()
{
    T2GUIFont *pFont = Unk7F066560(m_pStyle->m_iFont);
    TFLOAT fWidth, fHeight;
    TUnk80135224::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    if (m_pStyle->m_fWidth == -1.0f)
        SetFont(pFont, GetLongestLineWidth(m_wszText, pFont, fWidth * 0.85f, m_pStyle->m_fScale));
    else
        SetFont(pFont, m_pStyle->m_fWidth * fWidth);
    SetScale(m_pStyle->m_fScale);
}

void TUnk7F071B74::ShowText(const TWCHAR *a_wszText, TBOOL a_bApplyStyle)
{
    SetText(a_wszText);
    if (a_bApplyStyle == TTRUE)
        ApplyStyle();
}

void TUnk7F071B74::PlayFade(TBOOL a_bPlaying)
{
    m_oFade.SetPlaying(a_bPlaying);
}

void TUnk7F071B74::PlayScaling(TBOOL a_bPlaying)
{
    m_oScaling.SetPlaying(a_bPlaying);
}

void TUnk7F071B74::SetFlag170(TUINT32 a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiFlags170 |= a_uiFlag;
    else
        m_uiFlags170 &= ~a_uiFlag;
}

void TUnk7F071B74::Tick(TFLOAT a_fDeltaTime)
{
    if (IsFlag170(FLAG170_Animated)) {
        if (IsFlag170(FLAG170_Fades))
            m_oFade.Update(a_fDeltaTime);
        if (IsFlag170(FLAG170_Scales))
            m_oScaling.Update(a_fDeltaTime);
    }
    TUnk7F18DF4C::Tick(a_fDeltaTime);
}

void TUnk7F071B74::SetStyle(const TUnk7F071B74Style *a_pStyle)
{
    m_pStyle = a_pStyle;
    ApplyStyle();
}

void TUnk7F071B74::ResetColour()
{
    SetColour(PackColour(m_pStyle->m_afColour[0], m_pStyle->m_afColour[1], m_pStyle->m_afColour[2], 1.0f));
}

void TUnk7F071B74::StartFade(const TUnk7F0676F4 &a_rcSettings, TUnk7F18BD34 *a_pElement)
{
    m_oFade.Start(a_rcSettings, a_pElement);
}

void TUnk7F071B74::StartScaling(const TUnk7F0676F4 &a_rcSettings, TUnk7F18BD34 *a_pElement)
{
    m_oScaling.Start(a_rcSettings, a_pElement);
}
