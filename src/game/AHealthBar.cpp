// A bar that shows a value.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/AHealthBar.h"

static TUINT32 s_auiColours[AHealthBar::NUM_BARS];

AHealthBar::AHealthBar() {}

AHealthBar::~AHealthBar()
{
    for (TINT i = 0; i < NUM_BARS; i++)
        m_aBars[i].RemoveSelf();
}

void AHealthBar::Init()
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
        m_aBars[i].SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        AddChildTail(&m_aBars[i]);
    }
    SetDimensions(300.0f, 15.0f);
    SetGroups(1);
}

void AHealthBar::SetValue(TINT a_iValue)
{
    m_iValue = a_iValue;
    TFLOAT fWidth = (TFLOAT)a_iValue / m_iMax * 150.0f;
    TFLOAT fHalfHeight = 7.0f;
    AGUIPolygon &rBar = m_aBars[BAR_Value];
    TVector2 *pPoints = rBar.GetPoints();
    pPoints[0].Set(-fWidth, -fHalfHeight);
    pPoints[1].Set(fWidth, -fHalfHeight);
    pPoints[2].Set(-fWidth, fHalfHeight);
    pPoints[3].Set(fWidth, fHalfHeight);
    rBar.m_bHasDimensions = TFALSE;
}
