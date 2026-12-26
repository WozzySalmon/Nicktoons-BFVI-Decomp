#ifndef GAME_AANIMATEDVALUESETTINGS_H
#define GAME_AANIMATEDVALUESETTINGS_H

#include "toshi/Defines.h"

// The settings of an animated value; the constructor sets the defaults. Code
// in game/AAnimatedValue.cpp.
class AAnimatedValueSettings {
public:
    // m_iMode: once to the largest or the smallest value, or on and on
    enum {
        MODE_Up,
        MODE_Down,
        MODE_LoopFromMin,
        MODE_LoopFromMax
    };

    AAnimatedValueSettings();
    AAnimatedValueSettings operator=(const AAnimatedValueSettings &a_rcOther);

    TFLOAT m_fMax; // 0x0: its largest value,
    TFLOAT m_fMin; // 0x4: its smallest,
    TFLOAT m_fStopValue; // 0x8: the one it stops at,
    TINT m_iHasStopValue;   // 0xC: if that is set,
    TFLOAT m_fStartValue; // 0x10: and the one it starts with
    TFLOAT m_fPeriod; // 0x14: the time from one to the other and back
    TINT m_iMode;   // 0x18: 0 starts upwards and 1 downwards, 2 and 3 are the same without an end
    TINT m_iCount;   // 0x1C: how often it passes the end
};

#endif
