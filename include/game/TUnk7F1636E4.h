#ifndef GAME_TUNK7F1636E4_H
#define GAME_TUNK7F1636E4_H

#include "toshi/TVector4.h"

// What a hit does to an entity (0x50 bytes), sent with packet 6.
struct TUnk7F1636E4 {
    TUnk7F1636E4(TINT a_iUnk1 = 0, const TVector4 &a_rcPosition = TVector4::VEC_ZERO, TINT a_iDamage = 0, TINT a_iRecoil = 1,
                 const TVector4 &a_rcDirection = TVector4::VEC_ZERO, TINT a_iUnk2 = 0) __asm__("fn_7F1636E4");

    TINT m_iUnk00;           // 0x00: the kind of attack
    TVector4 m_vPosition;    // 0x10
    TINT m_iDamage;          // 0x20
    TINT m_iRecoil;          // 0x24
    TVector4 m_vDirection;   // 0x30
    TUINT8 m_aUnk40[0x10];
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
    TVector4 m_vDirection; // 0x20
    TFLOAT m_fUnk30;       // 0x30
};

#endif
