// Unit 0x7F18DF4C-0x7F18E2CC: T2GUITextBox (include/toshi/T2GUITextBox.h), the text
// of the GUI.

#include <new>
#include "toshi/T2GUITextBox.h"

T2GUITextBox::T2GUITextBox()
    : m_bShadow(TFALSE), m_fShadowX(5.0f), m_fShadowY(5.0f), m_uiShadowColour(0x80000000), m_wszText(TNULL),
      m_pFont(TNULL), m_fScale(1.0f), m_iAlign(T2GUIFont::ALIGN_Center), m_bFixedSize(TFALSE)
{
}

T2GUITextBox::~T2GUITextBox()
{
}

void T2GUITextBox::SetFont(T2GUIFont *a_pFont, TFLOAT a_fWidth)
{
    m_pFont = a_pFont;
    m_fWidth = a_fWidth;
    m_bDimensionsDirty = TTRUE;
    m_bFixedSize = TFALSE;
}

void T2GUITextBox::SetFixedSize(TBOOL a_bFixed, TFLOAT a_fWidth, TFLOAT a_fHeight)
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

void T2GUITextBox::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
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

TFLOAT T2GUITextBox::GetWidth()
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    return fWidth;
}

TFLOAT T2GUITextBox::GetHeight()
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    return fHeight;
}

TFLOAT T2GUITextBox::GetLineHeight()
{
    return m_pFont == TNULL ? 0.0f : m_pFont->GetLineHeight();
}

void T2GUITextBox::Render(T2GUIFont::CharCallback a_fnCallback)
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

void T2GUITextBox::Render()
{
    Render(TNULL);
    T2GUIElement::Render();
}

// Left out by the original linker: only its constants are in .rodata. As
// SetAlpha, for the shadow.
static TSTRIPPED void T2GUITextBox_SetShadowAlpha(T2GUITextBox *a_pText, TFLOAT a_fAlpha)
{
    a_pText->m_uiShadowColour &= 0xFFFFFF00;
    a_pText->m_uiShadowColour |= (TUINT32)(a_fAlpha * 255.0f);
}

void T2GUITextBox::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
}
