// A textured polygon that can fade and change its size.
#include <new>
#include "toshi/TMemory.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"

AGUIPolygon::AGUIPolygon()
{
    m_uiAnimFlags = 0;
}

AGUIPolygon::~AGUIPolygon()
{
}

void AGUIPolygon::PlayFade(TBOOL a_bPlaying)
{
    m_oFade.SetPlaying(a_bPlaying);
}

void AGUIPolygon::PlayScaling(TBOOL a_bPlaying)
{
    m_oScaling.SetPlaying(a_bPlaying);
}

void AGUIPolygon::SetAnimFlag(TUINT32 a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiAnimFlags |= a_uiFlag;
    else
        m_uiAnimFlags &= ~a_uiFlag;
}

void AGUIPolygon::Tick(TFLOAT a_fDeltaTime)
{
    if (HasAnimFlag(AGUIText::ANIMFLAG_Animated)) {
        if (HasAnimFlag(AGUIText::ANIMFLAG_Fades))
            m_oFade.Update(a_fDeltaTime);
        if (HasAnimFlag(AGUIText::ANIMFLAG_Scales))
            m_oScaling.Update(a_fDeltaTime);
    }
    T2GUIPolygon::Tick(a_fDeltaTime);
}

void AGUIPolygon::StartScaling(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oScaling.Start(a_rcSettings, a_pElement);
}

void AGUIPolygon::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
}

void AGUIPolygon::SetAnimated(TBOOL a_bAnimated)
{
    if (a_bAnimated)
        m_uiAnimFlags |= AGUIText::ANIMFLAG_Animated;
    else
        m_uiAnimFlags &= ~AGUIText::ANIMFLAG_Animated;
}

void AGUIPolygon::ResetFade()
{
    m_oFade.Reset();
}

void AGUIPolygon::ResetScaling()
{
    m_oScaling.Reset();
}
