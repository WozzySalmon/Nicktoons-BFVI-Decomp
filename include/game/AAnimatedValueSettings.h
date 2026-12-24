#ifndef GAME_AANIMATEDVALUESETTINGS_H
#define GAME_AANIMATEDVALUESETTINGS_H

#include "toshi/Defines.h"

// The settings of an animated value; the constructor sets the defaults. Code
// in game/AAnimatedValue.cpp.
class AAnimatedValueSettings {
public:
    AAnimatedValueSettings();
    AAnimatedValueSettings operator=(const AAnimatedValueSettings &a_rcOther);

    TFLOAT m_fUnk00; // 0x0: its largest value,
    TFLOAT m_fUnk04; // 0x4: its smallest,
    TFLOAT m_fUnk08; // 0x8: the one it stops at,
    TINT m_iUnk0C;   // 0xC: if that is set,
    TFLOAT m_fUnk10; // 0x10: and the one it starts with
    TFLOAT m_fUnk14; // 0x14: the time from one to the other and back
    TINT m_iUnk18;   // 0x18: 0 starts upwards and 1 downwards, 2 and 3 are the same without an end
    TINT m_iUnk1C;   // 0x1C: how often it passes the end
};

#endif
