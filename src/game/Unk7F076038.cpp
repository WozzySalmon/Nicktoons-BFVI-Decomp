// A bar that shows a value.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/TUnk7F076038.h"

static TUINT32 s_auiColours[TUnk7F076038::NUM_BARS] __asm__("lbl_80136220");

TUnk7F076038::TUnk7F076038() {}

TUnk7F076038::~TUnk7F076038()
{
    for (TINT i = 0; i < NUM_BARS; i++)
        m_aBars[i].RemoveSelf();
}

void TUnk7F076038::Init()
{
    s_auiColours[BAR_Back] = 0xFF0000FF;
    s_auiColours[BAR_Value] = 0x00FF00FF;
    for (TINT i = 0; i < NUM_BARS; i++) {
        m_aBars[i].CreateBuffers(4);
        TFLOAT fHalfWidth = 150.0f;
        TFLOAT fHalfHeight = 7.0f;
        TVector2 *pPoints = m_aBars[i].GetPoints();
        pPoints[0].Set(-fHalfWidth, -fHalfHeight);
        pPoints[1].Set(fHalfWidth, -fHalfHeight);
        pPoints[2].Set(-fHalfWidth, fHalfHeight);
        pPoints[3].Set(fHalfWidth, fHalfHeight);
        m_aBars[i].m_bHasDimensions = TFALSE;
        m_aBars[i].SetColour(s_auiColours[i]);
        m_aBars[i].SetAnchors(0, 0);
        AddChildTail(&m_aBars[i]);
    }
    SetDimensions(300.0f, 15.0f);
    SetUnk50(1);
}

void TUnk7F076038::SetValue(TINT a_iValue)
{
    m_iValue = a_iValue;
    TFLOAT fWidth = (TFLOAT)a_iValue / m_iMax * 150.0f;
    TFLOAT fHalfHeight = 7.0f;
    TUnk7F0701C0 &rBar = m_aBars[BAR_Value];
    TVector2 *pPoints = rBar.GetPoints();
    pPoints[0].Set(-fWidth, -fHalfHeight);
    pPoints[1].Set(fWidth, -fHalfHeight);
    pPoints[2].Set(-fWidth, fHalfHeight);
    pPoints[3].Set(fWidth, fHalfHeight);
    rBar.m_bHasDimensions = TFALSE;
}
