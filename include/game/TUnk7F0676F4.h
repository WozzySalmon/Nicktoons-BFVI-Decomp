#ifndef GAME_TUNK7F0676F4_H
#define GAME_TUNK7F0676F4_H

#include "toshi/Defines.h"

// An animation's parameters; the constructor sets the defaults.
class TUnk7F0676F4 {
public:
    TUnk7F0676F4() __asm__("fn_7F0676F4");

    TFLOAT m_fUnk00;
    TFLOAT m_fUnk04;
    TFLOAT m_fUnk08;
    TINT m_iUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
};

#endif
