#ifndef GAME_AATTACKMESSAGE_H
#define GAME_AATTACKMESSAGE_H

#include "toshi/TVector4.h"

// What a hit does to an entity (OpenToshi's; 0x50 bytes), sent with the packets
// MESSAGE_PlayerAttack, MESSAGE_EnemyAttack and MESSAGE_PropAttack. Code in
// game/AAttackMessage.cpp.
struct AAttackMessage {
    // Named after what sends them. IsBlockedByShell (game/ASandBreath.cpp) shows
    // that the unused ones are projectiles.
    enum ATTACK {
        ATTACK_Other, // props, bosses, falls
        ATTACK_DannyMelee,
        ATTACK_DannyBolt,
        ATTACK_BobMelee,
        ATTACK_BobBubble,
        ATTACK_BobBubbleStream,
        ATTACK_PatrickMelee,
        ATTACK_PatrickSlide,
        ATTACK_SamMelee,
        ATTACK_SamPeeler,
        ATTACK_SandyMelee,
        ATTACK_SandyStar,
        ATTACK_TimmyMelee,
        ATTACK_WandaStar,
        ATTACK_Pound, // the players' jump attack
        ATTACK_ThrownShell,
        ATTACK_Coconuke,
        ATTACK_DamnBirdPeck,
        ATTACK_SandGruntMelee,
        ATTACK_SandGruntMissile,
        ATTACK_SandMonsterJump,
        ATTACK_Catch, // the player is held (sand breath, the Great Carapace)
        ATTACK_Release, // and let go
        ATTACK_CrustyArmouredMelee,
        ATTACK_CrustyBoomerang,
        ATTACK_UnusedProjectile0,
        ATTACK_TurfGruntMelee,
        ATTACK_TurfMonster,
        ATTACK_UnusedProjectile1,
        ATTACK_WildBoar,
        ATTACK_RockMonsterSwing,
        ATTACK_RockMonsterJump,
        ATTACK_UnusedProjectile2,
        ATTACK_InsectGuard,
        ATTACK_VolcanicGruntMelee,
        ATTACK_VolcanicGruntMissile,
        ATTACK_FuriousFloraMelee,
        ATTACK_SeedPod, // traps the player for a while
        ATTACK_OozeSandGrunt,
        ATTACK_OozeTurfGrunt,
        ATTACK_VegieBruteMelee,
        ATTACK_VegieBruteSeedPod,
        ATTACK_VegieBruteCounter,
        ATTACK_TurretMissile,
        NUM_ATTACKS
    };

    AAttackMessage(TINT a_eType = 0, const TVector4 &a_rcPosition = TVector4::VEC_ZERO, TINT a_iDamage = 0, TINT a_iRecoil = 1,
                   const TVector4 &a_rcDirection = TVector4::VEC_ZERO, TINT a_iDamageBoost = 0);

    TINT m_eType;          // 0x00: ATTACK
    TVector4 m_vPosition;  // 0x10
    TINT m_iDamage;        // 0x20
    TINT m_iRecoil;        // 0x24
    TVector4 m_vDirection; // 0x30
    TINT m_iDamageBoost;         // 0x40
};

// The simpler data of MESSAGE_TrapAttack (0x60 bytes).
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
