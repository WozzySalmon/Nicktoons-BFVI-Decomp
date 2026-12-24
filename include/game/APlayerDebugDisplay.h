#ifndef GAME_APLAYERDEBUGDISPLAY_H
#define GAME_APLAYERDEBUGDISPLAY_H

#include "game/T2GUIElement.h"
#include "game/T2GUITextBox.h"
#include "game/TStaticSingleton.h"
#include "toshi/TString16.h"

// Shows the players' health and energy as text, to test the game (0x168
// bytes). Code in game/APlayerDebugDisplay.cpp.
class APlayerDebugDisplay : public T2GUIElement, public TStaticSingleton<APlayerDebugDisplay> {
public:
    enum {
        NUM_LINES = 2 // one for each player
    };

    APlayerDebugDisplay();
    virtual ~APlayerDebugDisplay();
    virtual void Tick(TFLOAT a_fDeltaTime);

    static APlayerDebugDisplay *ms_pSingleton __asm__("lbl_80135594");

    // 0x54 is the empty base.
    T2GUITextBox m_aTexts[NUM_LINES]; // 0x58
    TString16 m_aStrings[NUM_LINES];  // 0x150
};

#endif
