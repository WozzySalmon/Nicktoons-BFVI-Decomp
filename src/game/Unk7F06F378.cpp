// An animation that fades GUI elements.
#include <new>
#include "toshi/TMemory.h"
#include "game/AGUIFadeAnimation.h"
#include "game/TUnk7F0665A4.h"
#include "game/T2GUIElement.h"

AGUIFadeAnimation::AGUIFadeAnimation()
    : AGUIAnimation(TNULL)
{
}

AGUIFadeAnimation::~AGUIFadeAnimation()
{
}

void AGUIFadeAnimation::Start(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oValue.SetSettings(a_rcSettings);
    AddElement(a_pElement);
    m_oValue.SetPlaying(TTRUE, TFALSE);
}

void AGUIFadeAnimation::Update(TFLOAT a_fDeltaTime)
{
    if (m_bPlaying) {
        m_oValue.Update(a_fDeltaTime);
        TINT iNumElements = m_oElements.Size();
        for (TINT i = 0; i < iNumElements; i++)
            GetElement(i)->SetAlpha(m_oValue.GetValue());
        if (m_oValue.IsFinished() == TTRUE)
            SetPlaying(TFALSE);
    }
}

void AGUIFadeAnimation::Reset()
{
    m_oValue.Reset();
}

void AGUIFadeAnimation::SetPlaying(TBOOL a_bPlaying)
{
    m_oValue.SetPlaying(a_bPlaying, TFALSE);
    m_bPlaying = a_bPlaying;
}
