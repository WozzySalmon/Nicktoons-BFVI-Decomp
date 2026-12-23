// An animation that changes the colour of GUI elements.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F069CF4.h"

// A removed function; only its number is left.
static TSTRIPPED TFLOAT TUnk7F069CF4_Stripped() { return 0.0f; }

TUnk7F069CF4::TUnk7F069CF4()
    : TUnk7F069FD0(TNULL), m_uiFrom(0), m_uiTo(0)
{
}

TUnk7F069CF4::~TUnk7F069CF4()
{
}

void TUnk7F069CF4::Start(TUnk7F18BD34 *a_pElement, TUINT32 a_uiFrom, TUINT32 a_uiTo, TFLOAT a_fTime)
{
    SetColours(a_uiFrom, a_uiTo, a_fTime);
    AddElement(a_pElement);
    m_oValue.SetPlaying(TTRUE, TFALSE);
}

void TUnk7F069CF4::SetColours(TUINT32 a_uiFrom, TUINT32 a_uiTo, TFLOAT a_fTime)
{
    TUnk7F0676F4 oSettings;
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

void TUnk7F069CF4::Update(TFLOAT a_fDeltaTime)
{
    if (m_bPlaying) {
        m_oValue.Update(a_fDeltaTime);
        TINT iNumElements = m_oElements.Size();
        TUnk7F18BD34 *pElement = TNULL;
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

void TUnk7F069CF4::Reset()
{
    m_oValue.Reset();
}

void TUnk7F069CF4::SetPlaying(TBOOL a_bPlaying)
{
    m_oValue.SetPlaying(a_bPlaying, TFALSE);
    m_bPlaying = a_bPlaying;
}
