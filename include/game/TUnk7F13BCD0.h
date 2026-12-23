#ifndef GAME_TUNK7F13BCD0_H
#define GAME_TUNK7F13BCD0_H

#include "game/TUnk7F18DF4C.h"

// A GUI element with a text for each pickup type, 0x36FC bytes; nothing makes
// one. Code in game/Unk7F13BCD0.cpp.
class TUnk7F13BCD0 : public TUnk7F18BD34 {
public:
    enum { NUM_TEXTS = 22 };

    struct Text {
        TUnk7F18DF4C m_oText;    // 0x0
        TWCHAR m_awcText[0x100]; // 0x7C
    };

    virtual ~TUnk7F13BCD0();
    virtual void Tick(TFLOAT a_fDeltaTime);

    Text m_aTexts[NUM_TEXTS]; // 0x54
};

#endif
