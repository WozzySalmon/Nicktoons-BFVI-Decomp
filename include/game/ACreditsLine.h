#ifndef GAME_ACREDITSLINE_H
#define GAME_ACREDITSLINE_H

#include "toshi/T2GUITextBox.h"

// A line of the credits (0x84 bytes): a text that rises, and is hidden once it
// is above the screen. Code in game/ACreditsLine.cpp.
class ACreditsLine : public T2GUITextBox {
public:
    ACreditsLine();
    virtual ~ACreditsLine();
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
