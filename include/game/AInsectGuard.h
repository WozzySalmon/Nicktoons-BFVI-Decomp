#ifndef GAME_AINSECTGUARD_H
#define GAME_AINSECTGUARD_H

#include "game/AEnemy.h"

struct AInsectGuardData;

// A guard enemy, an insect. Code in
// game/AInsectGuard.cpp.
class AInsectGuard : public AEnemy {
    TDECLARE_CLASS();

public:
    enum {
        STATE_Attack = 19,
        STATE_AttackEnd = 20,
        STATE_Warn = 21
    };

    AInsectGuard();
    virtual ~AInsectGuard();

    virtual void OnDataLoad();
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TINT GetMaxLife();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    virtual TFLOAT GetRecoilFactor();
    virtual void InitFidgetState();
    virtual TBOOL UpdateFidgetState(TFLOAT a_fDeltaTime);
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);
    virtual void InitDeathState();
    virtual TBOOL UpdateDeathState(TFLOAT a_fDeltaTime);
    virtual TINT GetSquad();
    virtual TINT GetMaxTasks();
    virtual TFLOAT GetLeaderRange();
    virtual TFLOAT GetFidgetFreq();
    virtual TFLOAT GetWidthScale();
    virtual void InitWarnState();
    virtual TBOOL UpdateWarnState(TFLOAT a_fDeltaTime);

    AInsectGuardData *GetData() const TSTRIPPED;
};

inline AInsectGuardData *AInsectGuard::GetData() const { return (AInsectGuardData *)GetTypeData(); }

#endif
