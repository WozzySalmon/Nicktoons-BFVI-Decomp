#ifndef GAME_APLAYERBEHAVIOUR_H
#define GAME_APLAYERBEHAVIOUR_H

#include "game/AAIBehaviour.h"
#include "game/TUnk7F14A068.h"

class AAIHint;
class AAISchedule;
class APlayerEntity;

// The behaviour of a player the AI plays, the companion (0x1110 bytes): follows
// the human player, fights who attacks it, teleports when it's left behind.
// The name is Nicktoons Unite!'s, whose class does the same. Code in
// game/Unk7F165BF8.cpp.
class APlayerBehaviour : public AAIBehaviour {
public:
    // m_eForced
    enum {
        FORCED_None = 4
    };

    // m_eAttacker
    enum ATTACKER {
        ATTACKER_None,
        ATTACKER_Monster, // a rock or sand monster: it flees
        ATTACKER_Other
    };

    APlayerBehaviour(ABaseEntity *a_pEntity);
    virtual ~APlayerBehaviour();

    virtual void Unk7F0C4B8C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C4B90();
    virtual TUINT32 Unk7F0C4B94() const;
    virtual void Unk7F0C4B9C(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual void OnScheduleFinished(TINT a_eSchedule, TINT a_iResult);
    virtual void SelectSchedule();
    virtual void UpdateEnvironment();
    virtual TBOOL IsEnemy(ABaseEntity *a_pEntity);
    virtual TINT ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange);
    virtual void JustBeenAttacked(ABaseEntity *a_pAttacker);
    virtual void BeenAttackedTimedout();
    virtual TBOOL GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TFLOAT GetAttackRangeOptimal();
    // Where to follow a_pPlayer (TNULL: the closest human); TFALSE if there's
    // nowhere to go.
    virtual TBOOL Unk7F1665A4(TVector4 &a_rvPosition, APlayerEntity *a_pPlayer);
    virtual TBOOL Unk7F166E50(const TVector4 &a_rcPosition, TINT a_iAttackType);
    // Each starts a schedule if there's a reason to: a forced one, the
    // teleport search, a hint.
    virtual TBOOL Unk7F166B04();
    virtual TBOOL Unk7F165F00();
    virtual TBOOL Unk7F166D5C();

    // Starts the search for a place to teleport to.
    TBOOL Unk7F165FE4();
    // How far outside the view it has to be to teleport.
    TFLOAT Unk7F16609C();
    // Is the closest human player near and somewhere else than last time?
    TBOOL Unk7F16667C();
    void Unk7F166AFC(TINT a_eForced);
    APlayerEntity *GetPlayer();
    void Unk7F166C30(TVector4 &a_rvPosition, TVector4 &a_rvFacing);
    void Unk7F166C7C(const TVector4 &a_rcPosition, const TVector4 &a_rcFacing);
    // Is a_pHint for it now?
    TBOOL Unk7F166CC8(AAIHint *a_pHint);
    TBOOL Unk7F166E88(const TVector4 &a_rcPosition);
    // TFALSE for the rock and sand monsters, which it can't fight.
    TBOOL Unk7F166EC8(ABaseEntity *a_pEntity);
    TBOOL Unk7F166F64();

    TBOOL IsUnk10Flagged(TUINT a_uiFlag) const TSTRIPPED;

    AAISchedule *m_pSchedule;      // 0xD0
    TINT m_eAttacker;              // 0xD4: ATTACKER
    ABaseEntity *m_pAttacker;      // 0xD8
    TINT m_eForced;                // 0xDC: a schedule it has to start
    TVector4 m_vHintPosition;      // 0xE0
    TVector4 m_vHintFacing;        // 0xF0
    TUnk7F14A068 m_oTeleport;      // 0x100
    TFLOAT m_fTeleportTimer;       // 0x10E0
    TVector4 m_vFollowedPosition __attribute__((aligned(16))); // 0x10F0
    TINT m_iUnk1100;               // 0x1100
    AAIHint *m_pHint;              // 0x1104
};

inline TBOOL APlayerBehaviour::IsUnk10Flagged(TUINT a_uiFlag) const
{
    return (m_uiUnk10 & a_uiFlag) != 0;
}

#endif
