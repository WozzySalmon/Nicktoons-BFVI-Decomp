// An animation that scales GUI elements.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F070970.h"
#include "game/TUnk7F0665A4.h"
#include "game/T2GUIElement.h"

TUnk7F070970::TUnk7F070970()
    : TUnk7F069FD0(TNULL)
{
}

TUnk7F070970::~TUnk7F070970()
{
}

void TUnk7F070970::Start(const TUnk7F0676F4 &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oValue.SetSettings(a_rcSettings);
    AddElement(a_pElement);
    m_oValue.SetPlaying(TTRUE, TFALSE);
}

void TUnk7F070970::Update(TFLOAT a_fDeltaTime)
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

void TUnk7F070970::Reset()
{
    m_oValue.Reset();
}

void TUnk7F070970::SetPlaying(TBOOL a_bPlaying)
{
    m_oValue.SetPlaying(a_bPlaying, TFALSE);
    m_bPlaying = a_bPlaying;
}
