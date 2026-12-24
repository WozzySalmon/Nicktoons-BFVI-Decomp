#ifndef GAME_ALOADINGTEXT_H
#define GAME_ALOADINGTEXT_H

#include "game/AGUIText.h"

// The "loading" text with up to three dots that come one by one (0x37C
// bytes). Code in game/ALoadingText.cpp.
class ALoadingText : public AGUIText {
public:
    ALoadingText();
    virtual ~ALoadingText();
    virtual void Tick(TFLOAT a_fDeltaTime);

    TWCHAR m_awText[0x100]; // 0x174
    TINT m_iNumDots;        // 0x374
    TFLOAT m_fTime;         // 0x378
};

#endif
