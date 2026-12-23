#ifndef GAME_TUNK7F06FFA8_H
#define GAME_TUNK7F06FFA8_H

#include "game/TUnk7F071B74.h"

// The "loading" text with up to three dots that come one by one (0x37C
// bytes). Code in game/Unk7F06FFA8.cpp.
class TUnk7F06FFA8 : public TUnk7F071B74 {
public:
    TUnk7F06FFA8();
    virtual ~TUnk7F06FFA8();
    virtual void Tick(TFLOAT a_fDeltaTime);

    TWCHAR m_awText[0x100]; // 0x174
    TINT m_iNumDots;        // 0x374
    TFLOAT m_fTime;         // 0x378
};

#endif
