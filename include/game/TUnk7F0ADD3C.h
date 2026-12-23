#ifndef GAME_TUNK7F0ADD3C_H
#define GAME_TUNK7F0ADD3C_H

#include "toshi/Defines.h"

struct TUnk7F0ADD3C {
    void Unk7F0ADED8(TINT a_iResult) __asm__("fn_7F0ADED8");
    void Unk7F0ADFA8() __asm__("fn_7F0ADFA8");
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04; // 0x4: set while an autosave runs
    TUINT8 m_aUnk08[0x4];
    TINT m_iUnk0C; // 0xC: whether autosave is on
    TUINT8 m_aUnk10[0x34c];
    TBOOL IsUnk35C() const { return m_iUnk35C != 0; }
    TINT m_iUnk35C;
};

#endif
