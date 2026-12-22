#ifndef GAME_TUNK7F18EC00_H
#define GAME_TUNK7F18EC00_H

#include "toshi/Defines.h"

class TUnk7F18EC00 {
public:
    TUINT8 m_aUnk00[0x14c];
    TINT m_iUnk14C;

    const TCHAR *Unk7F0879DC();
    TINT Unk7F087A40();
    const TCHAR *Unk7F087960(TINT a_iValue) __asm__("fn_7F087960");
    TINT Unk7F087A00(TINT a_iValue) __asm__("fn_7F087A00");
    void *Unk7F18ECE0(TINT a_iIndex) __asm__("fn_7F18ECE0");
};

#endif
