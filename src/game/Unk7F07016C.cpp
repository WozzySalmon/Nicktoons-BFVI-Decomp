// A textured polygon that can fade and change its size.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F071B74.h"

TUnk7F0701C0::TUnk7F0701C0()
{
    m_uiFlags158 = 0;
}

TUnk7F0701C0::~TUnk7F0701C0()
{
}

void TUnk7F0701C0::PlayFade(TBOOL a_bPlaying)
{
    m_oFade.SetPlaying(a_bPlaying);
}

void TUnk7F0701C0::PlayScaling(TBOOL a_bPlaying)
{
    m_oScaling.SetPlaying(a_bPlaying);
}

void TUnk7F0701C0::SetFlag158(TUINT32 a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiFlags158 |= a_uiFlag;
    else
        m_uiFlags158 &= ~a_uiFlag;
}

void TUnk7F0701C0::Tick(TFLOAT a_fDeltaTime)
{
    if (IsFlag158(TUnk7F071B74::FLAG170_Animated)) {
        if (IsFlag158(TUnk7F071B74::FLAG170_Fades))
            m_oFade.Update(a_fDeltaTime);
        if (IsFlag158(TUnk7F071B74::FLAG170_Scales))
            m_oScaling.Update(a_fDeltaTime);
    }
    T2GUIPolygon::Tick(a_fDeltaTime);
}

void TUnk7F0701C0::StartScaling(const TUnk7F0676F4 &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oScaling.Start(a_rcSettings, a_pElement);
}

void TUnk7F0701C0::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
}

void TUnk7F0701C0::SetAnimated(TBOOL a_bAnimated)
{
    if (a_bAnimated)
        m_uiFlags158 |= TUnk7F071B74::FLAG170_Animated;
    else
        m_uiFlags158 &= ~TUnk7F071B74::FLAG170_Animated;
}

void TUnk7F0701C0::ResetFade()
{
    m_oFade.Reset();
}

void TUnk7F0701C0::ResetScaling()
{
    m_oScaling.Reset();
}
