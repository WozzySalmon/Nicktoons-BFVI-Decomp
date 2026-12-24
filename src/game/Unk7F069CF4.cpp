// An animation that changes the colour of GUI elements.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/TUnk7F0665A4.h"
#include "game/AGUIColourAnimation.h"

AGUIColourAnimation::AGUIColourAnimation()
    : AGUIAnimation(TNULL), m_uiFrom(0), m_uiTo(0)
{
}

AGUIColourAnimation::~AGUIColourAnimation()
{
}

void AGUIColourAnimation::Start(T2GUIElement *a_pElement, TUINT32 a_uiFrom, TUINT32 a_uiTo, TFLOAT a_fTime)
{
    SetColours(a_uiFrom, a_uiTo, a_fTime);
    AddElement(a_pElement);
    m_oValue.SetPlaying(TTRUE, TFALSE);
}

void AGUIColourAnimation::SetColours(TUINT32 a_uiFrom, TUINT32 a_uiTo, TFLOAT a_fTime)
{
    AAnimatedValueSettings oSettings;
    oSettings.m_fUnk00 = GetColourDistance(a_uiFrom, a_uiTo);
    oSettings.m_iUnk0C = 0;
    oSettings.m_fUnk04 = 0.0f;
    oSettings.m_fUnk10 = 0.0f;
    oSettings.m_fUnk14 = a_fTime;
    oSettings.m_iUnk18 = 2;
    m_oValue.SetSettings(oSettings);
    m_uiFrom = a_uiFrom;
    m_uiTo = a_uiTo;
}

void AGUIColourAnimation::Update(TFLOAT a_fDeltaTime)
{
    if (m_bPlaying) {
        m_oValue.Update(a_fDeltaTime);
        TINT iNumElements = m_oElements.Size();
        T2GUIElement *pElement = TNULL;
        TUINT32 uiColour = 0;
        for (TINT i = 0; i < iNumElements; i++) {
            pElement = GetElement(i);
            StepColour(m_uiFrom, m_uiTo, uiColour, TFALSE, m_oValue.GetValue());
            TFLOAT fR, fG, fB, fA;
            UnpackColour(uiColour, fR, fG, fB, fA);
            SetElementRGB(pElement, fR, fG, fB);
        }
        if (m_oValue.IsFinished() == TTRUE)
            SetPlaying(TFALSE);
    }
}

void AGUIColourAnimation::Reset()
{
    m_oValue.Reset();
}

void AGUIColourAnimation::SetPlaying(TBOOL a_bPlaying)
{
    m_oValue.SetPlaying(a_bPlaying, TFALSE);
    m_bPlaying = a_bPlaying;
}
