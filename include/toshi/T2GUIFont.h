#ifndef TOSHI_T2GUIFONT_H
#define TOSHI_T2GUIFONT_H

#include "toshi/Defines.h"

class T2GUIMaterial;

// A character of a font definition (0xC bytes; OpenBarnyard's
// T2GUIFontDefCharacterData).
struct T2GUIFontDefCharacterData {
    TINT8 m_iUnused0;           // 0x0
    TINT8 m_iUnused1;           // 0x1
    TUINT16 m_uiPosX;        // 0x2
    TUINT16 m_uiPosY;        // 0x4
    TUINT8 m_uiCharWidth;    // 0x6
    TUINT8 m_uiCharHeight;   // 0x7
    TINT8 m_iLeftPadding;    // 0x8
    TINT8 m_iRightPadding;   // 0x9
    TINT8 m_iYOffset;        // 0xA
    TINT8 m_iUnusedB;           // 0xB
};

// A font definition as the font file has it (OpenBarnyard's T2GUIFontDef with
// one texture name instead of a count of them).
struct T2GUIFontDef {
    void *m_pUnused0;                            // 0x0
    const TCHAR *m_szTextureName;             // 0x4
    TINT8 m_iLetterSpacing;                   // 0x8
    TINT8 m_iLinesMargin;                     // 0x9
    TUINT8 m_uiLineHeight;                    // 0xA
    TUINT8 m_uiUnusedB;                          // 0xB
    TUINT16 m_uiMaxCharacter;                 // 0xC
    TUINT16 m_uiMinCharacter;                 // 0xE
    TINT32 m_iUnused10;                          // 0x10
    TINT32 *m_pCharactersMap;                 // 0x14
    T2GUIFontDefCharacterData *m_pCharactersData; // 0x18
};

// A GUI font (OpenBarnyard's T2GUIFont with a single material): the font
// definition and the material of its texture. Code in toshi/T2GUIFont.cpp.
class T2GUIFont {
public:
    // How lines are aligned
    enum {
        ALIGN_Left,
        ALIGN_Center,
        ALIGN_Right
    };

    // Called for every drawn character with its index in the line; it may move
    // the character and the rest of the line.
    typedef void (*CharCallback)(TINT a_iCharIndex, TFLOAT *a_pOffsetX, TFLOAT *a_pOffsetY);

    T2GUIFont();
    ~T2GUIFont();

    TBOOL Create(T2GUIFontDef *a_pFontDef);
    void Destroy();
    TFLOAT GetLineHeight();
    TFLOAT GetLinesMargin();
    // The width of the longest line of the text (0 for no text or font).
    TFLOAT GetTextWidth(const TWCHAR *a_wszText, TFLOAT a_fScale);
    TFLOAT GetTextWidth(const TWCHAR *a_wszText, TINT a_iTextLength, TFLOAT a_fScale);
    // The height of the text broken into lines at most a_fMaxWidth wide.
    TFLOAT GetTextHeightWrapped(const TWCHAR *a_wszText, TFLOAT a_fMaxWidth, TFLOAT a_fScale);
    void DrawTextWrapped(const TWCHAR *a_wszText, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight,
                         TUINT32 a_uiColour, TFLOAT a_fScale, TINT a_iAlign, CharCallback a_fnCallback);
    void DrawTextSingleLine(const TWCHAR *a_wszText, TINT a_iTextLength, TFLOAT a_fX, TFLOAT a_fY, TUINT32 a_uiColour,
                            TFLOAT a_fScale, CharCallback a_fnCallback);

    T2GUIFontDef *m_pFontDef; // 0x0
    T2GUIMaterial *m_pMaterial; // 0x4
};

#endif
