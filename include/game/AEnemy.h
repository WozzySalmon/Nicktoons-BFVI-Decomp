#ifndef GAME_AENEMY_H
#define GAME_AENEMY_H

#include "game/ACharEntity.h"
#include "game/TUnk7F090298.h"

class AEnemy;
class APropTriggerEnemyGroup;
struct TUnk80135554Path;

// The base of the enemies (OpenToshi's; 0x1F0 bytes, abstract): the enemy
// manager (AEnemyManager) makes and keeps them, and hands them out to the
// triggers of the level. Code in game/Unk7F0CC468.cpp.
class AEnemy : public ACharEntity {
    TDECLARE_CLASS();

public:
    // m_uiEnemyFlags
    enum {
        ENEMYFLAG_Active = 0x1,     // it is in the level
        ENEMYFLAG_Unk2 = 0x2,       // its jump isn't thrown by the motor
        ENEMYFLAG_NoHitEffects = 0x4
    };

    // m_uiFlags198
    enum {
        FLAG198_InactiveTimedOut = 0x1, // out of the high level of detail for too long
        FLAG198_CanTimeOut = 0x2
    };

    // The states all enemies have.
    enum {
        STATE_Idle = 0,
        STATE_Fidget = 1,
        STATE_Walk = 2,
        STATE_Run = 3,
        STATE_Recoil1 = 4,
        STATE_Recoil2 = 5,
        STATE_Recoil3 = 6,
        STATE_KnockUp = 7,        // thrown up by recoil 4
        STATE_KnockDown = 8,
        STATE_KnockLand = 9,
        STATE_KnockGetUp = 10,
        STATE_BlownUp = 11,       // by recoil 5, or dying
        STATE_BlownDown = 12,
        STATE_BlownLand = 13,
        STATE_BlownGetUp = 14,
        STATE_Dead15 = 15,
        STATE_Dead = 16,
        STATE_Fall = 17,
        STATE_FallLand = 18
    };

    AEnemy();
    virtual ~AEnemy();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void Create();
    virtual void PostCreate();
    virtual void OnDataLoad();
    virtual void SetVisible(TBOOL a_bVisible);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TINT HandleFallenThroughWorld(); // OpenToshi's HandleFallenThroughWorld
    virtual void SetBBox(TVector4 a_vHalfSize);
    virtual TINT Unk7F0C29AC();
    virtual TINT Unk7F0C29B4();
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual TFLOAT GetFleeRange();
    virtual void StartStatesForTask(TINT a_eTask);
    virtual void OnRecoil(TINT a_iRecoil);
    virtual TBOOL CanHit(ABaseEntity *a_pEntity);
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    virtual void UpdateFacing(TFLOAT a_fDeltaTime);
    virtual TBOOL UpdateKnock(TFLOAT a_fDeltaTime);
    virtual void InitIdleState();
    virtual TBOOL UpdateIdleState(TFLOAT a_fDeltaTime);
    virtual void InitFidgetState();
    virtual TBOOL UpdateFidgetState(TFLOAT a_fDeltaTime);
    virtual void InitMoveState();
    virtual TBOOL UpdateMoveState(TFLOAT a_fDeltaTime);
    virtual void InitDeathState();
    virtual TBOOL UpdateDeathState(TFLOAT a_fDeltaTime);

    // Each enemy has its own.
    virtual TINT GetMaxLife() = 0;
    // Which of the manager's lists it is in.
    virtual TINT GetSquad() = 0;
    // It comes into the level or leaves it.
    virtual void SetActive(TBOOL a_bActive, TBOOL a_bUnk);
    virtual TBOOL IsInvulnerable();
    virtual void OnDeath(const AEntityIOPacket &a_rcPacket);
    virtual void OnAttackTimedOut(ABaseEntity *a_pTarget); // it had its target for itself too long
    virtual TINT GetMaxTasks();      // how many schedules are remembered
    virtual TFLOAT GetLeaderRange(); // how near it stays to its leader
    virtual TFLOAT GetFidgetFreq();
    // Forgets this one if it is its selected enemy.
    virtual void Unk89(ABaseEntity *a_pEntity);
    virtual void TakeDamage(TINT a_iDamage);
    virtual TBOOL Unk91();
    virtual TBOOL CanChangeEnemy();
    virtual void OnInactiveTimeOut();
    virtual void UpdateLowLOD(TFLOAT a_fDeltaTime);
    virtual void UpdateMediumLOD(TFLOAT a_fDeltaTime);
    // More states for tasks: Init starts one, Update returns TTRUE at its end.
    virtual void InitTask12State();
    virtual TBOOL UpdateTask12State(TFLOAT a_fDeltaTime);
    virtual void InitTask31State();
    virtual TBOOL UpdateTask31State(TFLOAT a_fDeltaTime);
    virtual void InitTask28State();
    virtual TBOOL UpdateTask28State(TFLOAT a_fDeltaTime);
    virtual void InitTask34State();
    virtual TBOOL UpdateTask34State(TFLOAT a_fDeltaTime);
    virtual void Unk104(TFLOAT a_fDeltaTime);
    virtual void InitFallState();
    virtual TBOOL UpdateFallState(TFLOAT a_fDeltaTime);
    // Jumps to a_rcTarget, or at its selected enemy for VEC_ZERO. Returns
    // whether it can.
    virtual TBOOL StartJump(const TVector4 &a_rcTarget, TBOOL a_bUnk);
    virtual TFLOAT GetJumpSpeed();
    virtual TFLOAT GetJumpMin();
    virtual TFLOAT GetJumpMax();
    virtual TFLOAT GetJumpExtra(); // how much farther than the enemy
    virtual TBOOL Unk112(ABaseEntity *a_pEntity);
    virtual void Unk113();
    virtual TFLOAT GetWidthScale();
    virtual void SetAlpha(TFLOAT a_fAlpha);
    virtual TBOOL CanPlayFallSchedule();
    // Whether it jumps although AAIMoveProbe::CheckGroundMove says no.
    virtual TBOOL Unk117(TVector4 &a_rvGoal, TINT a_iResult);
    virtual void Unk118();

    TBOOL HasEnemyFlag(TUINT a_uiFlag) const TSTRIPPED;
    void SetEnemyFlag(TUINT a_uiFlag, TBOOL a_bSet) TSTRIPPED;
    TBOOL HasFlag198(TUINT a_uiFlag) const TSTRIPPED;
    TBOOL HasFinishedTask(TINT a_eTask) const TSTRIPPED;

    // Gives it back to its trigger and to the enemy manager.
    void ReleaseToWrapper();
    void SetShadowHidden(TBOOL a_bHidden);
    void UpdateActiveTime(TFLOAT a_fDeltaTime);
    void UpdateFallTime(TFLOAT a_fDeltaTime);
    // While it jumps; TFALSE at the end.
    TBOOL UpdateJump(TFLOAT a_fDeltaTime);
    void LaunchJump(TBOOL a_bUnk);
    // The path finding forgets its collision flags.
    void ResetCollisionFlags();
    // The states of being thrown and of dying.
    TBOOL IsRecoilState(TINT a_iState);
    void SpawnPickups();
    // It fades out at a_fTime of a_fMaxTime.
    void SetTimeRatio(TFLOAT a_fTime, TFLOAT a_fMaxTime);
    TVector4 GetScaledHalfSize();
    void SetPath(TUnk80135554Path *a_pPath, TINT a_iPoint);
    // Where the current point of its path is, VEC_ZERO without one.
    TVector4 GetPathPoint();
    // Goes on to the next point.
    void NextPathPoint();
    // Whether it is on the way to the last point of its path.
    TBOOL IsAtLastPathPoint();
    TBOOL IsBlownUp();
    void SetTrigger(APropTriggerEnemyGroup *a_pTrigger);

    TUINT m_uiEnemyFlags;                // 0x170
    TFLOAT m_fUnk174;
    ABaseEntity *m_pUnk178;              // 0x178: what it comes out of
    TVector4 m_vJump;                    // 0x180: the speed of its jump
    TFLOAT m_fJumpTime;                  // 0x190
    TFLOAT m_fFallTime;                  // 0x194
    TUINT m_uiFlags198;                  // 0x198
    TFLOAT m_fClosestEnemyDist;          // 0x19C
    TINT m_iPickupType;                  // 0x1A0: what it drops
    TINT m_iNumPickups;                  // 0x1A4
    TFLOAT m_fActiveTime;                // 0x1A8
    APropTriggerEnemyGroup *m_pTrigger;  // 0x1AC
    TUnk80135554Path *m_pPath;           // 0x1B0
    TINT m_iPathStart;                   // 0x1B4
    TINT m_iPathPoint;                   // 0x1B8: -1 for none
    TBOOL m_bPathLoops;                  // 0x1BC
    TUnk7F090298 m_oShadow;              // 0x1C0
};

inline TBOOL AEnemy::HasEnemyFlag(TUINT a_uiFlag) const { return (m_uiEnemyFlags & a_uiFlag) != 0; }

inline void AEnemy::SetEnemyFlag(TUINT a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiEnemyFlags |= a_uiFlag;
    else
        m_uiEnemyFlags &= ~a_uiFlag;
}

inline TBOOL AEnemy::HasFlag198(TUINT a_uiFlag) const { return (m_uiFlags198 & a_uiFlag) != 0; }
inline TBOOL AEnemy::HasFinishedTask(TINT a_eTask) const { return m_eCurrentTask != a_eTask; }

#endif
