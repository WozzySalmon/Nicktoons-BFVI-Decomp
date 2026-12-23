// A table of elements.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/TUnk7F06F588.h"

TUnk7F06F588::TUnk7F06F588(TINT a_iNumRows, TINT a_iNumColumns, TFLOAT a_fRowGap, TFLOAT a_fColumnGap)
    : m_bPlaced(TFALSE), m_iNumRows(a_iNumRows), m_iNumColumns(a_iNumColumns), m_fRowGap(a_fRowGap), m_fColumnGap(a_fColumnGap)
{
    m_pHeights = new TFLOAT[m_iNumRows];
    m_pWidths = new TFLOAT[m_iNumColumns];
    m_ppElements = new TUnk7F18BD34 *[m_iNumRows * m_iNumColumns];
    for (TINT i = 0; i < m_iNumRows * m_iNumColumns; i++)
        m_ppElements[i] = TNULL;
}

TUnk7F06F588::~TUnk7F06F588()
{
    TFree(m_pWidths);
    TFree(m_pHeights);
    TFree(m_ppElements);
}

void TUnk7F06F588::AddElement(TUnk7F18BD34 *a_pElement, TINT a_iRow, TINT a_iColumn)
{
    m_ppElements[a_iRow * m_iNumColumns + a_iColumn] = a_pElement;
    m_bPlaced = TFALSE;
    AddChildTail(a_pElement);
}

void TUnk7F06F588::RemoveElement(TUnk7F18BD34 *a_pElement)
{
    for (TINT i = 0; i < m_iNumRows * m_iNumColumns; i++) {
        if (m_ppElements[i] == a_pElement)
            m_ppElements[i] = TNULL;
    }
    m_bPlaced = TFALSE;
    a_pElement->RemoveSelf();
}

TUnk7F18BD34 *TUnk7F06F588::GetElement(TINT a_iRow, TINT a_iColumn)
{
    return m_ppElements[a_iRow * m_iNumColumns + a_iColumn];
}

void TUnk7F06F588::Tick(TFLOAT a_fDeltaTime)
{
    if (!m_bPlaced)
        Layout();
    TUnk7F18BD34::Tick(a_fDeltaTime);
}

void TUnk7F06F588::Layout()
{
    for (TINT i = 0; i < m_iNumRows; i++)
        m_pHeights[i] = 0.0f;
    for (TINT i = 0; i < m_iNumColumns; i++)
        m_pWidths[i] = 0.0f;

    for (TINT iRow = 0; iRow < m_iNumRows; iRow++) {
        for (TINT iColumn = 0; iColumn < m_iNumColumns; iColumn++) {
            TUnk7F18BD34 *pElement = m_ppElements[iRow * m_iNumColumns + iColumn];
            if (pElement) {
                TFLOAT fWidth, fHeight;
                pElement->GetDimensions(fWidth, fHeight);
                m_pWidths[iColumn] = TMath::Max(m_pWidths[iColumn], fWidth);
                m_pHeights[iRow] = TMath::Max(m_pHeights[iRow], fHeight);
            }
        }
    }

    TFLOAT fX = 0.0f;
    TFLOAT fY = 0.0f;
    for (TINT iRow = 0; iRow < m_iNumRows; iRow++) {
        fX = 0.0f;
        for (TINT iColumn = 0; iColumn < m_iNumColumns; iColumn++) {
            TUnk7F18BD34 *pElement = m_ppElements[iRow * m_iNumColumns + iColumn];
            if (pElement) {
                TFLOAT fWidth, fHeight;
                pElement->GetDimensions(fWidth, fHeight);
                pElement->m_oTransform.SetTranslation(fX, fY);
            }
            if (m_pWidths[iColumn] > 0.0f)
                fX += m_fColumnGap + m_pWidths[iColumn];
        }
        if (m_pHeights[iRow] > 0.0f)
            fY += m_fRowGap + m_pHeights[iRow];
    }
    SetDimensions(fX, fY);
    m_bPlaced = TTRUE;
}
