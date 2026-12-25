#ifndef GAME_ASANDMONSTER_H
#define GAME_ASANDMONSTER_H

#include "game/AAIJumpTrajectory.h"
#include "game/ASandGrunt.h"

class ASandBreath;
struct ASandMonsterData;

// The big sand grunt, which jumps at the players. Weakened, it stands stunned (0x320 bytes). Code in
// game/ASandMonster.cpp.
class ASandMonster : public ASandGrunt {
    TDECLARE_CLASS();

public:
    enum {
        STATE_BreathStart = 23,
        STATE_Breath = 24,
        STATE_BreathEnd = 25,
        STATE_BreathRecover = 26,
        STATE_JumpStart = 27,
        STATE_Jump = 28,
        STATE_JumpHover = 29,
        STATE_JumpFall = 30,
        STATE_JumpEnd = 31,
        STATE_StunStart = 32,
        STATE_Stunned = 33,
        STATE_StunEnd = 34,
        STATE_InQuicksand = 35,
        STATE_Block = 36,
        STATE_TurnRight = 37,
        STATE_TurnLeft = 38
    };

    ASandMonster();
    virtual ~ASandMonster();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void OnDataLoad();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TINT GetMaxLife();
    virtual TBOOL IsDead();
    virtual void ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection);
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TBOOL CanHit(ABaseEntity *a_pEntity);
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    virtual const TurnSettings *GetTurnSettings();
    virtual TBOOL UpdateKnock(TFLOAT a_fDeltaTime);
    virtual TFLOAT GetRecoilFactor();
    virtual void InitIdleState();
    virtual TBOOL UpdateIdleState(TFLOAT a_fDeltaTime);
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);
    virtual TBOOL UpdateDeathState(TFLOAT a_fDeltaTime);
    virtual TINT GetSquad();
    virtual void SetActive(TBOOL a_bActive, TBOOL a_bHidden);
    virtual TBOOL IsInvulnerable();
    virtual TINT GetMaxTasks();
    virtual TBOOL IsStunned();
    virtual void InitStunState();
    virtual TBOOL UpdateStunState(TFLOAT a_fDeltaTime);
    virtual void UpdateTurnState(TFLOAT a_fDeltaTime);
    virtual TFLOAT GetTrapTime();
    virtual TFLOAT GetShakeOffTime();
    virtual TFLOAT GetShakeDelay();

    TFLOAT GetQuicksandScale();
    void OnQuicksand(); // the quicksand has it; does nothing
    void PushBack(const TVector4 &a_rcDirection);
    // Stunned it can't be hurt; after it, it has all its health again.
    void SetStunned(TBOOL a_bStunned);
    void InitJump();
    void HitGround(const TVector4 &a_rcPosition);
    // Whether the last attack failed; forgets it.
    TBOOL CheckAttackFailed();
    TBOOL HasVictim();
    TBOOL IsBreathOver();
    void StopBreath();
    ABaseEntity *GetBreathVictim();

    ASandMonsterData *GetData() const TSTRIPPED;

    AAIJumpTrajectory m_oTrajectory; // 0x220
    TVector4 m_vLanding;             // 0x2E0: the top of its jump
    TFLOAT m_fJumpSpeed;             // 0x2F0
    TINT m_iMouthNode;               // 0x2F4
    ASandBreath *m_pBreath;         // 0x2F8
    TFLOAT m_fStunTimer;             // 0x2FC
    TBOOL m_bStunned;                // 0x300
    TINT m_iInvulnerable;                  // 0x304: nothing can hit it
    TINT m_iNumHits;                 // 0x308: since its last task
    TBOOL m_bBlocking;               // 0x30C
    TBOOL m_bCanJump;                // 0x310
};

inline ASandMonsterData *ASandMonster::GetData() const { return (ASandMonsterData *)GetTypeData(); }

#endif
