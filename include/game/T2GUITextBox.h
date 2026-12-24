#ifndef GAME_T2GUITEXTBOX_H
#define GAME_T2GUITEXTBOX_H

#include "game/T2GUIFont.h"
#include "game/T2GUIElement.h"

// A GUI element that draws a text (0x7C bytes; OpenBarnyard's T2GUITextBox).
// The width is the one the text is laid out in and the height what that takes.
// Code in game/Unk7F18DF4C.cpp.
class T2GUITextBox : public T2GUIElement {
public:
    T2GUITextBox() __asm__("fn_7F18DF4C");
    virtual ~T2GUITextBox();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual TFLOAT GetWidth();
    virtual TFLOAT GetHeight();
    virtual void SetWidth(TFLOAT a_fWidth);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);

    void SetFont(T2GUIFont *a_pFont, TFLOAT a_fWidth);
    void SetFont(T2GUIFont *a_pFont) TSTRIPPED;
    // With a_bFixed the size is the one given; else only the width is, and the
    // height is worked out.
    void SetFixedSize(TBOOL a_bFixed, TFLOAT a_fWidth, TFLOAT a_fHeight);
    TFLOAT GetLineHeight();
    // Draws the text, and first its shadow if it has one.
    void Unk7F18E198(T2GUIFont::CharCallback a_fnCallback) __asm__("fn_7F18E198");
    void SetText(const TWCHAR *a_wszText) TSTRIPPED;
    void SetAlign(TINT a_iAlign) TSTRIPPED;
    void SetScale(TFLOAT a_fScale) TSTRIPPED;

    TBOOL m_bShadow;          // 0x54
    TFLOAT m_fShadowX;        // 0x58
    TFLOAT m_fShadowY;        // 0x5C
    TUINT32 m_uiShadowColour; // 0x60
    const TWCHAR *m_wszText;  // 0x64
    T2GUIFont *m_pFont;       // 0x68
    TFLOAT m_fScale;          // 0x6C
    TINT m_iAlign;            // 0x70: 0 left, 1 centre, 2 right
    TBOOL m_bDimensionsDirty; // 0x74: the height has to be worked out
    TBOOL m_bFixedSize;       // 0x78
};

inline void T2GUITextBox::SetWidth(TFLOAT a_fWidth)
{
    m_fWidth = a_fWidth;
    m_bDimensionsDirty = TTRUE;
}

inline void T2GUITextBox::SetFont(T2GUIFont *a_pFont)
{
    m_pFont = a_pFont;
    m_bDimensionsDirty = TTRUE;
}

inline void T2GUITextBox::SetText(const TWCHAR *a_wszText)
{
    m_wszText = a_wszText;
    m_bDimensionsDirty = TTRUE;
}

inline void T2GUITextBox::SetScale(TFLOAT a_fScale)
{
    m_fScale = a_fScale;
    m_bDimensionsDirty = TTRUE;
}

inline void T2GUITextBox::SetAlign(TINT a_iAlign)
{
    m_iAlign = a_iAlign;
}

#endif
