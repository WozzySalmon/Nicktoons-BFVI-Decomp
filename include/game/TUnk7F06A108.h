#ifndef GAME_TUNK7F06A108_H
#define GAME_TUNK7F06A108_H

#include "toshi/Defines.h"

// The start of the lists at 0x2284 of TUnk7F077878 (a T2Vector of pointers;
// of what isn't known yet). Code in game/Unk7F065C84.cpp.
struct TUnk7F06A108 {
    // In game/Unk7F004000.cpp's original.
    TINT Size() const __asm__("fn_7F00514C");

    TINT m_iCount;       // 0x0
    void *m_apItems[10]; // 0x4
};

#endif
