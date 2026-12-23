// Unit 0x7F0AE88C-0x7F0AED7C: TUnk7F0AE88C, the subtitles of a voice or film
// (include/game/TUnk7F0AED7C.h).
#include <new>
#include "game/T2GUIFontManager.h"
#include "game/TUnk7F0AED7C.h"
#include "game/TUnk80135760.h"
#include "toshi/TMemory.h"

TUnk7F0AE88C::TUnk7F0AE88C()
{
    m_fTime = 0.0f;
    m_fScale = 1.0f;
    m_pData = TNULL;
    m_iItem = 0;
    m_wszText = TNULL;
}

TUnk7F0AE88C::~TUnk7F0AE88C() {}

void TUnk7F0AE88C::Reset()
{
    m_fTime = 0.0f;
    m_fScale = 1.0f;
    m_pData = TNULL;
    m_iItem = 0;
    m_wszText = TNULL;
    m_oText.SetText(TNULL);
    m_oText.RemoveSelf();
}

void TUnk7F0AE88C::Start(TUnk7F0AE88CData *a_pData)
{
    Reset();
    m_pData = a_pData;
    if (a_pData->m_iCount > 0 && a_pData->m_aItems[0].m_iStart <= m_fTime * 0.001f)
        m_wszText = a_pData->m_aItems[0].m_wszText;
    Show();
}

void TUnk7F0AE88C::SetLength(TFLOAT a_fLength)
{
    if (m_pData == TNULL)
        return;
    TINT iCount = m_pData->m_iCount;
    m_fScale = a_fLength / ((TFLOAT)m_pData->m_aItems[iCount - 1].m_iEnd * 0.001f);
}

void TUnk7F0AE88C::SetTime(TFLOAT a_fTime)
{
    if (m_pData == TNULL)
        return;
    // Time only goes back when it starts again.
    TINT iItem = 0;
    if (a_fTime >= m_fTime)
        iItem = m_iItem;
    TINT iCount = m_pData->m_iCount;
    for (; iItem < iCount; iItem++) {
        if (a_fTime < m_pData->m_aItems[iItem].m_iEnd * m_fScale * 0.001f)
            break;
    }
    if (iItem < m_pData->m_iCount) {
        m_iItem = iItem;
        m_fTime = a_fTime;
        const TUnk7F0AE88CItem &rcItem = m_pData->m_aItems[iItem];
        TFLOAT fStart = rcItem.m_iStart * m_fScale * 0.001f;
        TFLOAT fEnd = rcItem.m_iEnd * m_fScale * 0.001f;
        if (a_fTime >= fStart && a_fTime < fEnd)
            m_wszText = rcItem.m_wszText;
        else
            m_wszText = TNULL;
    } else {
        m_wszText = TNULL;
    }
    m_oText.SetText(m_wszText);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constants
// are left.
static TSTRIPPED TFLOAT TUnk7F0AE88C_Stripped(TINT a_iTime)
{
    return a_iTime * 0.001f;
}

TBOOL TUnk7F0AE88C::Update(TFLOAT a_fDeltaTime)
{
    SetTime(m_fTime + a_fDeltaTime);
    return m_wszText != TNULL;
}

void TUnk7F0AE88C::Show()
{
    TUnk7F18BD34 *pRoot = lbl_80135760->GetRootElement();
    T2GUIFont *pFont = T2GUIFontManager::FindFont("Rekord_16");
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_oText.RemoveSelf();
    m_oText.SetFont(pFont, fWidth);
    m_oText.SetAlign(1);
    m_oText.SetAnchors(7, 7);
    m_oText.SetFixedSize(TTRUE, fWidth - 80.0f, 60.0f);
    m_oText.SetText(m_wszText);
    m_oText.Show();
    m_oText.SetUnk50(0x10);
    pRoot->AddChildTail(&m_oText);
}
