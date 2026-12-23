// Unit 0x7F18DF4C-0x7F18E2CC: TUnk7F18DF4C (include/game/TUnk7F18DF4C.h), the text
// of the GUI.

#include <new>
#include "game/TUnk7F18DF4C.h"

TUnk7F18DF4C::TUnk7F18DF4C()
    : m_bShadow(TFALSE), m_fShadowX(5.0f), m_fShadowY(5.0f), m_uiShadowColour(0x80000000), m_wszText(TNULL),
      m_pFont(TNULL), m_fScale(1.0f), m_iAlign(1), m_bFixedSize(TFALSE)
{
}

TUnk7F18DF4C::~TUnk7F18DF4C()
{
}

void TUnk7F18DF4C::SetFont(T2GUIFont *a_pFont, TFLOAT a_fWidth)
{
    m_pFont = a_pFont;
    m_fWidth = a_fWidth;
    m_bDimensionsDirty = TTRUE;
    m_bFixedSize = TFALSE;
}

void TUnk7F18DF4C::SetFixedSize(TBOOL a_bFixed, TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_bFixedSize = a_bFixed;
    if (a_bFixed) {
        m_fWidth = a_fWidth;
        m_fHeight = a_fHeight;
        m_bDimensionsDirty = TFALSE;
    } else {
        m_fWidth = a_fWidth;
        m_bDimensionsDirty = TTRUE;
    }
}

void TUnk7F18DF4C::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    if (!m_bFixedSize && m_bDimensionsDirty) {
        if (m_wszText && m_pFont) {
            m_fHeight = m_pFont->GetTextHeightWrapped(m_wszText, m_fWidth, m_fScale);
        } else {
            m_fWidth = 0.0f;
            m_fHeight = 0.0f;
        }
        m_bDimensionsDirty = TFALSE;
    }
    a_rfWidth = m_fWidth;
    a_rfHeight = m_fHeight;
}

TFLOAT TUnk7F18DF4C::GetWidth()
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    return fWidth;
}

TFLOAT TUnk7F18DF4C::GetHeight()
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    return fHeight;
}

TFLOAT TUnk7F18DF4C::GetLineHeight()
{
    return m_pFont == TNULL ? 0.0f : m_pFont->GetLineHeight();
}

void TUnk7F18DF4C::Unk7F18E198(T2GUIFont::CharCallback a_fnCallback)
{
    if (m_pFont && m_wszText) {
        TFLOAT fWidth, fHeight;
        GetDimensions(fWidth, fHeight);
        TVector2 vecPos;
        vecPos.x = fWidth * -0.5f;
        vecPos.y = fHeight * -0.5f;
        if (m_bShadow == TTRUE)
            m_pFont->DrawTextWrapped(m_wszText, vecPos.x + m_fShadowX, vecPos.y + m_fShadowY, fWidth, fHeight,
                                     m_uiShadowColour, m_fScale, m_iAlign, a_fnCallback);
        m_pFont->DrawTextWrapped(m_wszText, vecPos.x, vecPos.y, fWidth, fHeight, m_uiColour, m_fScale, m_iAlign, a_fnCallback);
    }
}

void TUnk7F18DF4C::Render()
{
    Unk7F18E198(TNULL);
    TUnk7F18BD34::Render();
}

// Left out by the original linker: only its constants are in .rodata. As
// SetAlpha, for the shadow.
static TSTRIPPED void TUnk7F18DF4C_SetShadowAlpha(TUnk7F18DF4C *a_pText, TFLOAT a_fAlpha)
{
    a_pText->m_uiShadowColour &= 0xFFFFFF00;
    a_pText->m_uiShadowColour |= (TUINT32)(a_fAlpha * 255.0f);
}

void TUnk7F18DF4C::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
}
