#ifndef GAME_AROCKMONSTER_H
#define GAME_AROCKMONSTER_H

#include "game/AEnemy.h"

struct ARockMonsterData;

// The rock monster (0x210 bytes): swings its arm, and jumps on the players. Code in
// game/ARockMonster.cpp.
class ARockMonster : public AEnemy {
    TDECLARE_CLASS();

public:
    enum {
        STATE_SwingStart = 19,
        STATE_Swing = 20,
        STATE_SwingHit = 21,
        STATE_SwingEnd = 22,
        STATE_JumpStart = 23,
        STATE_JumpUp = 24,
        STATE_JumpFly = 25,
        STATE_JumpLand = 26,
        STATE_JumpEnd = 27,
        STATE_TurnRight = 28,
        STATE_TurnLeft = 29,
        STATE_Appear = 30,     // jumps along its path into the level
        STATE_AppearLand = 31,
        STATE_Block = 32,
        STATE_JumpBack = 33,
        STATE_JumpBackLand = 34
    };

    ARockMonster();
    virtual ~ARockMonster() {}

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnDataLoad();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TFLOAT GetStepUpHeight();
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual TFLOAT GetFleeRange();
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TINT GetMaxLife();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TBOOL CanHit(ABaseEntity *a_pEntity);
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    virtual const TurnSettings *GetTurnSettings();
    virtual TFLOAT GetRecoilFactor();
    virtual void AdjustAttackMessage(ABaseEntity *a_pTarget, void *a_pMessage);
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);
    virtual void InitBlockState();
    virtual TBOOL UpdateBlockState(TFLOAT a_fDeltaTime);
    virtual TINT GetSquad();
    virtual void SetActive(TBOOL a_bActive, TBOOL a_bHidden);
    virtual TBOOL IsInvulnerable();
    virtual TINT GetMaxTasks();
    virtual TFLOAT GetFidgetFreq();
    virtual void InitTask28State();
    virtual TBOOL UpdateTask28State(TFLOAT a_fDeltaTime);
    virtual void UpdateTurnState(TFLOAT a_fDeltaTime);
    virtual TFLOAT GetJumpSpeed();
    virtual TFLOAT GetJumpMin();
    virtual TFLOAT GetJumpMax();
    virtual TFLOAT GetJumpExtra();
    virtual TBOOL Unk112(ABaseEntity *a_pEntity);
    virtual TBOOL CanJumpAnyway(TVector4 &a_rvGoal, TINT a_iResult);
    virtual void ResetBadJumps();

    TBOOL UpdateJumpAttackState(TFLOAT a_fDeltaTime);
    TBOOL UpdateSwingState();
    void InitJumpBackState();
    TBOOL UpdateJumpBackState(TFLOAT a_fDeltaTime);
    TFLOAT GetQuicksandScale();
    void Kill();
    ARockMonsterData *GetData() const TSTRIPPED;

    TINT m_iUnused1F0;
    // Its collision masks while it is in the air.
    TINT m_iOldCollisionMask;  // 0x1F4
    TINT m_iOldCollisionGroup; // 0x1F8
    TINT m_iNumBadJumps;       // 0x1FC: jumps it couldn't do lately
    TFLOAT m_fBadJumpTimer;    // 0x200: until they are forgotten
};

inline ARockMonsterData *ARockMonster::GetData() const { return (ARockMonsterData *)GetTypeData(); }

#endif
