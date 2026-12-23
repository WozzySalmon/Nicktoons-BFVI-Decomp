#ifndef GAME_TUNK7F1636E4_H
#define GAME_TUNK7F1636E4_H

#include "toshi/TVector4.h"

// What a hit does to an entity (0x50 bytes), sent with packet 6.
struct TUnk7F1636E4 {
    TUnk7F1636E4(TINT a_iUnk1, const TVector4 *a_pPosition, TINT a_iDamage, TINT a_iRecoil, const TVector4 &a_rcDirection,
                 TINT a_iUnk2) __asm__("fn_7F1636E4");

    TUINT8 m_aUnk00[0x50];
};

#endif
