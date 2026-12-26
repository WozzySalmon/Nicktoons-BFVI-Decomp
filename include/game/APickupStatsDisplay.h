#ifndef GAME_APICKUPSTATSDISPLAY_H
#define GAME_APICKUPSTATSDISPLAY_H

#include "toshi/T2GUITextBox.h"

// A GUI element with a text for each pickup type, 0x36FC bytes; nothing makes
// one. Code in game/APickupStatsDisplay.cpp.
class APickupStatsDisplay : public T2GUIElement {
public:
    enum { NUM_TEXTS = 22 };

    struct Text {
        T2GUITextBox m_oText;    // 0x0
        TWCHAR m_awcText[0x100]; // 0x7C
    };

    virtual ~APickupStatsDisplay();
    virtual void Tick(TFLOAT a_fDeltaTime);

    Text m_aTexts[NUM_TEXTS]; // 0x54
};

#endif
