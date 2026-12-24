// An animation that scales GUI elements.
#include <new>
#include "toshi/TMemory.h"
#include "game/AGUIScaleAnimation.h"
#include "game/TUnk7F0665A4.h"
#include "game/T2GUIElement.h"

AGUIScaleAnimation::AGUIScaleAnimation()
    : AGUIAnimation(TNULL)
{
}

AGUIScaleAnimation::~AGUIScaleAnimation()
{
}

void AGUIScaleAnimation::Start(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oValue.SetSettings(a_rcSettings);
    AddElement(a_pElement);
    m_oValue.SetPlaying(TTRUE, TFALSE);
}

void AGUIScaleAnimation::Update(TFLOAT a_fDeltaTime)
{
    if (m_bPlaying) {
        m_oValue.Update(a_fDeltaTime);
        TINT iNumElements = m_oElements.Size();
        for (TINT i = 0; i < iNumElements; i++)
            SetElementScale(GetElement(i), m_oValue.GetValue());
        if (m_oValue.IsFinished() == TTRUE)
            SetPlaying(TFALSE);
    }
}

void AGUIScaleAnimation::Reset()
{
    m_oValue.Reset();
}

void AGUIScaleAnimation::SetPlaying(TBOOL a_bPlaying)
{
    m_oValue.SetPlaying(a_bPlaying, TFALSE);
    m_bPlaying = a_bPlaying;
}
