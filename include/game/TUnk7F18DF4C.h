#ifndef GAME_TUNK7F18DF4C_H
#define GAME_TUNK7F18DF4C_H

#include "game/TUnk7F18BD34.h"

class T2GUIFont;

// A GUI element that draws a text (0x7C bytes; OpenBarnyard's T2GUITextBox).
class TUnk7F18DF4C : public TUnk7F18BD34 {
public:
    TUnk7F18DF4C() __asm__("fn_7F18DF4C");
    virtual ~TUnk7F18DF4C();

    void Unk7F18DFF8(T2GUIFont *a_pFont, TFLOAT a_fUnk) __asm__("fn_7F18DFF8");
    void SetTextWidth(TFLOAT a_fWidth)
    {
        m_fWidth = a_fWidth;
        m_bDimensionsDirty = TTRUE;
    }
    void SetText(const TWCHAR *a_wszText)
    {
        m_wszText = a_wszText;
        m_bDimensionsDirty = TTRUE;
    }

    TUINT8 m_aUnk54[0x64 - 0x54];
    const TWCHAR *m_wszText;  // 0x64
    TUINT8 m_aUnk68[4];
    TFLOAT m_fScale;          // 0x6C
    TINT m_iUnk70;            // 0x70
    TBOOL m_bDimensionsDirty; // 0x74
    TUINT8 m_aUnk78[4];
};

#endif
