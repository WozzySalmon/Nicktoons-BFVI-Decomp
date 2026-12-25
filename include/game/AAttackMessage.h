#ifndef GAME_AATTACKMESSAGE_H
#define GAME_AATTACKMESSAGE_H

#include "toshi/TVector4.h"

// What a hit does to an entity (OpenToshi's; 0x50 bytes), sent with packet 6.
// Code in game/AAttackMessage.cpp.
struct AAttackMessage {
    AAttackMessage(TINT a_eType = 0, const TVector4 &a_rcPosition = TVector4::VEC_ZERO, TINT a_iDamage = 0, TINT a_iRecoil = 1,
                   const TVector4 &a_rcDirection = TVector4::VEC_ZERO, TINT a_iDamageBoost = 0);

    TINT m_eType;          // 0x00: the kind of attack
    TVector4 m_vPosition;  // 0x10
    TINT m_iDamage;        // 0x20
    TINT m_iRecoil;        // 0x24
    TVector4 m_vDirection; // 0x30
    TINT m_iDamageBoost;         // 0x40
};

// The simpler data of packet 32 (0x60 bytes).
struct ASimpleAttackMessage {
    ASimpleAttackMessage(const TVector4 &a_rcPosition, TINT a_iDamage, TINT a_iRecoil, const TVector4 &a_rcDirection, TFLOAT a_fTrapTime)
        : m_vPosition(a_rcPosition), m_iDamage(a_iDamage), m_iRecoil(a_iRecoil), m_vDirection(a_rcDirection), m_fTrapTime(a_fTrapTime)
    {
    }

    TVector4 m_vPosition;  // 0x0
    TINT m_iDamage;        // 0x10
    TINT m_iRecoil;        // 0x14
    TVector4 m_vDirection; // 0x20
    TFLOAT m_fTrapTime;       // 0x30
};

#endif
