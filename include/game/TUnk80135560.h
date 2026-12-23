#ifndef GAME_TUNK80135560_H
#define GAME_TUNK80135560_H

#include "toshi/T2DList.h"

class ABaseEntity;
class ACharEntity;
class TVector4;

// The values all enemies share.
struct TUnk80135560Inner {
    TUINT8 m_aUnk00[0x14];
    TINT m_iMaxBehaviourTasks; // 0x14: the size of AEnemyBehaviour's pool
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_afThreatFactors[6]; // 0x20
    TFLOAT m_fFrustrationStep;   // 0x38
    TFLOAT m_fFrustrationMax;    // 0x3C
    TUINT8 m_aUnk40[0x8];
    TFLOAT m_fUnk48;
    TFLOAT m_fUnk4C;
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
};

// The enemy manager (like OpenToshi's AEnemyManager; the class with its
// virtual functions is in game/GameWorld.h).
struct TUnk80135560 {
    // An enemy of a squad.
    struct SquadMember : public T2DList<SquadMember>::Node {
        ACharEntity *m_pEnemy; // 0x8
    };

    // a_pEnemy's target or leader changes.
    void Unk7F0D65A8(ABaseEntity *a_pEnemy, ABaseEntity *a_pTarget, TBOOL a_bUnk) __asm__("fn_7F0D65A8");
    void Unk7F0D66EC(ABaseEntity *a_pEnemy, ABaseEntity *a_pLeader) __asm__("fn_7F0D66EC");
    // How many of the squad have this target.
    TINT Unk7F0D6604(ABaseEntity *a_pTarget, TINT a_iSquad) __asm__("fn_7F0D6604");
    // Is this point beside a_pTarget still free?
    TBOOL Unk7F0D6B8C(ABaseEntity *a_pEnemy, ABaseEntity *a_pTarget, const TVector4 &a_rcPoint) __asm__("fn_7F0D6B8C");
    T2DList<SquadMember> *Unk7F0D6DAC(TINT a_iSquad) __asm__("fn_7F0D6DAC");

    TUINT8 m_aUnk00[0x320];
    TBOOL m_bCanSearchPoint; // 0x320: one search of a point beside a player each frame
    TUINT8 m_aUnk324[0x2C];
    TUnk80135560Inner *m_pUnk350;
};

#endif
