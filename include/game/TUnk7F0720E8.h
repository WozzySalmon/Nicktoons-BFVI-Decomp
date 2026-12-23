#ifndef GAME_TUNK7F0720E8_H
#define GAME_TUNK7F0720E8_H

#include "game/TUnk7F18DF4C.h"

// A line of the credits (0x84 bytes): a text that rises, and is hidden once it
// is above the screen. Code in game/Unk7F07209C.cpp.
class TUnk7F0720E8 : public TUnk7F18DF4C {
public:
    TUnk7F0720E8();
    virtual ~TUnk7F0720E8();
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Hides it, for a screen of this size.
    void Init(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // Shows a text, a_fGap below the screen.
    void Show(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TFLOAT a_fGap);
    // Whether it is far enough up for the next line.
    TBOOL IsOnScreen();

    TFLOAT m_fScreenHeight; // 0x7C
    TFLOAT m_fY;            // 0x80
};

#endif
