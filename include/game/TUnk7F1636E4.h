#ifndef GAME_TUNK7F1636E4_H
#define GAME_TUNK7F1636E4_H

#include "toshi/TVector4.h"

// What a hit does to an entity (0x50 bytes), sent with packet 6.
struct TUnk7F1636E4 {
    TUnk7F1636E4(TINT a_iUnk1, const TVector4 &a_rcPosition, TINT a_iDamage, TINT a_iRecoil, const TVector4 &a_rcDirection,
                 TINT a_iUnk2) __asm__("fn_7F1636E4");

    TUINT8 m_aUnk00[0x50];
};

// The simpler data of packet 32 (0x60 bytes).
struct TUnk7F15AC88Hit {
    TUnk7F15AC88Hit(const TVector4 &a_rcPosition, TINT a_iDamage, TINT a_iRecoil, const TVector4 &a_rcDirection, TFLOAT a_fUnk)
        : m_vPosition(a_rcPosition), m_iDamage(a_iDamage), m_iRecoil(a_iRecoil), m_vDirection(a_rcDirection), m_fUnk30(a_fUnk)
    {
    }

    TVector4 m_vPosition;  // 0x0
    TINT m_iDamage;        // 0x10
    TINT m_iRecoil;        // 0x14
    TUINT8 m_aUnk18[0x8];
    TVector4 m_vDirection; // 0x20
    TFLOAT m_fUnk30;       // 0x30
    TUINT8 m_aUnk34[0xC];
};

#endif
