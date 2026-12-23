#ifndef GAME_TUNK80135580_H
#define GAME_TUNK80135580_H

#include "toshi/Defines.h"

class TUnk80135580 {
public:
    TINT m_iUnk00;
    TINT m_iUnk04;
    TUINT8 m_aUnk08[0x8];
    TFLOAT m_fUnk10; // 0x10: how fast a player walks
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18; // 0x18: how fast a player runs
    TFLOAT m_fUnk1C; // 0x1C: how fast the companion catches up
    TUINT8 m_aUnk20[0x04];
    TFLOAT m_fUnk24;
    TUINT8 m_aUnk28[0x10];
    TFLOAT m_fUnk38;
    TUINT8 m_aUnk3C[0x1C];
    TFLOAT m_fUnk58;
    TUINT8 m_aUnk5C[0xE8 - 0x5C];
    TFLOAT m_fUnkE8;
    TFLOAT m_fUnkEC;
    TFLOAT m_fUnkF0;
    TUINT8 m_aUnkF4[0x114 - 0xF4];
    TFLOAT m_fUnk114;
    TFLOAT m_fUnk118;
    TFLOAT m_fUnk11C;
    TFLOAT m_fUnk120;
    TFLOAT m_fUnk124;
    TFLOAT m_fUnk128;
    TFLOAT m_fUnk12C;
    TFLOAT m_fUnk130;
    TFLOAT m_fUnk134;
};

#endif
