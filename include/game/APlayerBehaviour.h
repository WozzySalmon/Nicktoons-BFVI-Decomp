#ifndef GAME_APLAYERBEHAVIOUR_H
#define GAME_APLAYERBEHAVIOUR_H

#include "game/AAIBehaviour.h"
#include "game/ATeleportSearch.h"

class AAIHint;
class AAISchedule;
class APlayerEntity;

// The behaviour of a player the AI plays, the companion (0x1110 bytes): follows
// the human player, fights who attacks it, teleports when it's left behind.
// The name is Nicktoons Unite!'s, whose class does the same. Code in
// game/APlayerBehaviour.cpp.
class APlayerBehaviour : public AAIBehaviour {
public:
    // m_eForced: a schedule that it has to follow
    enum {
        FORCED_InteractLever,
        FORCED_GoToRun,
        FORCED_GoToWalk,
        FORCED_Celebrate, // the camera shows it (AGameCamera)
        FORCED_None
    };

    // m_eAttacker
    enum ATTACKER {
        ATTACKER_None,
        ATTACKER_Monster, // a rock or sand monster: it flees
        ATTACKER_Other
    };

    APlayerBehaviour(ABaseEntity *a_pEntity);
    virtual ~APlayerBehaviour();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ResetComponent();
    virtual TUINT32 IsEnabled() const;
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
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
    virtual TBOOL GetFollowPoint(TVector4 &a_rvPosition, APlayerEntity *a_pPlayer);
    virtual TBOOL IsInAttackRange(const TVector4 &a_rcPosition, TINT a_iAttackType);
    // Each starts a schedule if there's a reason to: a forced one, the
    // teleport search, a hint.
    virtual TBOOL TryForcedSchedule();
    virtual TBOOL TryTeleport();
    virtual TBOOL TryHint();

    // Starts the search for a place to teleport to.
    TBOOL StartTeleportSearch();
    // How far outside the view it has to be to teleport.
    TFLOAT GetTeleportViewDistance();
    // Is the closest human player near and somewhere else than last time?
    TBOOL HasClosePlayerMoved();
    void SetForcedSchedule(TINT a_eForced);
    APlayerEntity *GetPlayer();
    void GetHintPlace(TVector4 &a_rvPosition, TVector4 &a_rvFacing);
    void SetHintPlace(const TVector4 &a_rcPosition, const TVector4 &a_rcFacing);
    // Is a_pHint for it now?
    TBOOL CanUseHint(AAIHint *a_pHint);
    TBOOL IsNear(const TVector4 &a_rcPosition);
    // TFALSE for the rock and sand monsters, which it can't fight.
    TBOOL CanFight(ABaseEntity *a_pEntity);
    TBOOL IsSelectedEnemyInRange();

    TBOOL HasCondition(TUINT a_uiFlag) const TSTRIPPED;

    AAISchedule *m_pSchedule;      // 0xD0
    TINT m_eAttacker;              // 0xD4: ATTACKER
    ABaseEntity *m_pAttacker;      // 0xD8
    TINT m_eForced;                // 0xDC: a schedule it has to start
    TVector4 m_vHintPosition;      // 0xE0
    TVector4 m_vHintFacing;        // 0xF0
    ATeleportSearch m_oTeleport;      // 0x100
    TFLOAT m_fTeleportTimer;       // 0x10E0
    TVector4 m_vFollowedPosition; // 0x10F0
    TINT m_iGroundGoalResult;               // 0x1100
    AAIHint *m_pHint;              // 0x1104
};

inline TBOOL APlayerBehaviour::HasCondition(TUINT a_uiFlag) const
{
    return (m_uiConditions & a_uiFlag) != 0;
}

#endif
