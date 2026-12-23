#ifndef GAME_TUNK7F0720E8_H
#define GAME_TUNK7F0720E8_H

#include "game/TUnk7F18DF4C.h"

// A line of the credits (0x84 bytes): a text that rises, and is hidden once it
// is above the screen. Code in game/Unk7F065C84.cpp.
class TUnk7F0720E8 : public TUnk7F18DF4C {
public:
    TUnk7F0720E8() __asm__("fn_7F07209C");
    virtual ~TUnk7F0720E8();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F072280");

    // Hides it, for a screen of this size.
    void Unk7F072138(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F072138");
    // Shows a text, a_fGap below the screen.
    void Unk7F072198(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TFLOAT a_fGap) __asm__("fn_7F072198");
    // Whether it is far enough up for the next line.
    TBOOL Unk7F07235C();

    TFLOAT m_fScreenHeight; // 0x7C
    TFLOAT m_fY;            // 0x80
};

#endif
