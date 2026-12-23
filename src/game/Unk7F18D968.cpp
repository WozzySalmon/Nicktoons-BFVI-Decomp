// Unit 0x7F18D968-0x7F18DC14: TUnk7F18D968 (include/game/TUnk7F18D968.h), a GUI
// element that draws a textured polygon from a list of points.

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F18D968.h"
#include "game/TUnk80135760.h"

// The largest TFLOAT and its negative.
extern const TFLOAT lbl_80136CCC __asm__("lbl_80136CCC");
extern const TFLOAT lbl_80136CD0 __asm__("lbl_80136CD0");

TUnk7F18D968::TUnk7F18D968()
{
    m_pMaterial = TNULL;
    m_iNumPoints = 0;
    m_pPoints = TNULL;
    m_pUVs = TNULL;
    m_bHasDimensions = TFALSE;
}

TUnk7F18D968::~TUnk7F18D968()
{
    if (m_pUVs)
        delete[] m_pUVs;
    if (m_pPoints)
        delete[] m_pPoints;
}

void TUnk7F18D968::Unk7F18DA20(TINT a_iCount)
{
    m_iNumPoints = a_iCount;
    m_pPoints = new TVector2[a_iCount];
    m_pUVs = new TVector2[a_iCount];
}

TBOOL TUnk7F18D968::IsPointInside(const TFLOAT *a_pfPoint)
{
    return TFALSE;
}

void TUnk7F18D968::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    if (!m_bHasDimensions) {
        TFLOAT fMinX = lbl_80136CD0;
        TFLOAT fMaxX = lbl_80136CCC;
        TFLOAT fMinY = lbl_80136CD0;
        TFLOAT fMaxY = lbl_80136CCC;
        TVector2 *pPoint = m_pPoints;
        for (TINT i = 0; i < m_iNumPoints; i++) {
            if (!(fMinX <= pPoint->x))
                fMinX = pPoint->x;
            if (!(fMaxX >= pPoint->x))
                fMaxX = pPoint->x;
            if (!(fMinY <= pPoint->y))
                fMinY = pPoint->y;
            if (!(fMaxY >= pPoint->y))
                fMaxY = pPoint->y;
            pPoint++;
        }
        a_rfWidth = fMaxX - fMinX;
        a_rfHeight = fMaxY - fMinY;
        TVector2 &rSize = *(TVector2 *)&m_fWidth;
        rSize.Set(a_rfWidth, a_rfHeight);
        m_bHasDimensions = TTRUE;
    } else {
        a_rfWidth = m_fWidth;
        a_rfHeight = m_fHeight;
    }
}

void TUnk7F18D968::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
}

void TUnk7F18D968::Render()
{
    T2GUIRenderer *pRenderer = lbl_80135760->Unk7F18BAC4();
    pRenderer->SetMaterial(m_pMaterial);
    pRenderer->SetColour(m_uiColour);
    pRenderer->RenderTriStrip(m_pPoints, m_pUVs, m_iNumPoints);
    TUnk7F18BD34::Render();
}
