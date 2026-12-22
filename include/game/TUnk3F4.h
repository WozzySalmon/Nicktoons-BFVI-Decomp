#ifndef GAME_TUNK3F4_H
#define GAME_TUNK3F4_H

#include "toshi/Defines.h"

class TVector4;

class TUnk3F4 {
public:
    void Unk7F0C11A0(const TVector4 &a_rVec, TFLOAT a_f1, TFLOAT a_f2, TINT a_iNormalise) __asm__("fn_7F0C11A0");

    TUINT8 m_aUnk0[0x3f4];
    TUINT32 m_uiUnk3F4;
};

#endif
