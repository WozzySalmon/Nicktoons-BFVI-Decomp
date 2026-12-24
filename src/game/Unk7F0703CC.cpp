// A picture that can fade and change its size.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F071B74.h"

TUnk7F0703CC::TUnk7F0703CC()
{
    m_uiFlags168 = 0;
}

TUnk7F0703CC::~TUnk7F0703CC()
{
}

void TUnk7F0703CC::PlayFade(TBOOL a_bPlaying)
{
    m_oFade.SetPlaying(a_bPlaying);
}

void TUnk7F0703CC::PlayScaling(TBOOL a_bPlaying)
{
    m_oScaling.SetPlaying(a_bPlaying);
}

void TUnk7F0703CC::SetFlag168(TUINT32 a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiFlags168 |= a_uiFlag;
    else
        m_uiFlags168 &= ~a_uiFlag;
}

void TUnk7F0703CC::Tick(TFLOAT a_fDeltaTime)
{
    if (IsFlag168(TUnk7F071B74::FLAG170_Animated)) {
        if (IsFlag168(TUnk7F071B74::FLAG170_Fades))
            m_oFade.Update(a_fDeltaTime);
        if (IsFlag168(TUnk7F071B74::FLAG170_Scales))
            m_oScaling.Update(a_fDeltaTime);
    }
    T2GUIRectangle::Tick(a_fDeltaTime);
}

void TUnk7F0703CC::StartFade(const TUnk7F0676F4 &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oFade.Start(a_rcSettings, a_pElement);
}

void TUnk7F0703CC::StartScaling(const TUnk7F0676F4 &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oScaling.Start(a_rcSettings, a_pElement);
}
