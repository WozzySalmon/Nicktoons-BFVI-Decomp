#ifndef GAME_ATURFGRUNTMELEE_H
#define GAME_ATURFGRUNTMELEE_H

#include "game/ATurfGrunt.h"

struct ATurfGruntMeleeData;

// A turf grunt that hits with its hand (0x210 bytes). Code in
// game/ATurfGruntMelee.cpp.
class ATurfGruntMelee : public ATurfGrunt {
    TDECLARE_CLASS();

public:
    enum {
        STATE_AttackStart = 21,
        STATE_Attack = 22,
        STATE_AttackEnd = 23,
        STATE_Fidget2 = 24
    };

    ATurfGruntMelee();
    virtual ~ATurfGruntMelee();

    virtual void Create();
    virtual void OnDataLoad();
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual TINT GetMaxLife();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TFLOAT GetRecoilFactor();
    virtual TINT GetSquad();
    virtual TINT GetMaxTasks();
    virtual TFLOAT GetLeaderRange();
    virtual TFLOAT GetWidthScale();
    virtual void InitIdleState();
    virtual TBOOL UpdateIdleState(TFLOAT a_fDeltaTime);
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);
    virtual void Attack();

    TFLOAT GetEruptionRange();
    ATurfGruntMeleeData *GetData() const TSTRIPPED;

    TINT m_iHandNode; // 0x200
    TFLOAT m_fUnused204;
};

inline ATurfGruntMeleeData *ATurfGruntMelee::GetData() const { return (ATurfGruntMeleeData *)GetTypeData(); }

#endif
