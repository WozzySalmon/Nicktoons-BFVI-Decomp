#ifndef GAME_AINSECTGUARDBEHAVIOUR_H
#define GAME_AINSECTGUARDBEHAVIOUR_H

#include "game/AEnemyTypeData.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"

// The data of an AInsectGuard.
struct AInsectGuardData : public AEnemyTypeData {
    // This one keeps its damage where the others have the recoil.
    TINT m_iMeleeRecoil; // 0x80
    TFLOAT m_fChooseAttackRangeMin; // 0x84
    TFLOAT m_fChooseAttackRangeMax; // 0x88
    TFLOAT m_fAttackRangeMin; // 0x8C
    TFLOAT m_fAttackRangeMax; // 0x90
    TFLOAT m_fAttackRangeOptimal; // 0x94
    TFLOAT m_fAttackRecoverTime; // 0x98
    TFLOAT m_fAttackMinDot; // 0x9C
};

// Its behaviour (code in game/AInsectGuardBehaviour.cpp).
class AInsectGuardBehaviour : public AEnemyBehaviour {
public:
    AInsectGuardBehaviour(ABaseEntity *a_pEntity);
    virtual ~AInsectGuardBehaviour();
    virtual TFLOAT GetLOSMemoryTime();
    virtual TFLOAT GetAttackedTimeOut();
    virtual TFLOAT GetBeenAttackedTime();
    virtual void AddedNewEnemy(Enemy *a_pEnemy);
    virtual TBOOL GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TBOOL GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TFLOAT GetAttackRangeOptimal();
    virtual TINT GetSelectEnemyType();
    virtual TINT GetIdleType();
    virtual TINT GetAttackType();
    virtual TINT GetAttackedType();
    virtual void GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor);
    virtual TINT GetMaxMobSquadSize();
    virtual TINT GetMobBehaviourType();

    AInsectGuardData *GetData() const TSTRIPPED;
};

inline AInsectGuardData *AInsectGuardBehaviour::GetData() const { return (AInsectGuardData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/AInsectGuardSchedule.cpp).
class AInsectGuardSchedule : public AEnemySchedule {
public:
    enum {
        INSECTGUARDSCHEDULE_WarnEnemy = 53
    };

    enum {
        TASK_WarnEnemy = 45
    };

    AInsectGuardSchedule(ABaseEntity *a_pEntity);
    virtual ~AInsectGuardSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    static void InitialiseStatic();

    static const TScheduleTask ms_aWarnEnemy[];

    AInsectGuardData *GetData() const TSTRIPPED;
};

inline AInsectGuardData *AInsectGuardSchedule::GetData() const { return (AInsectGuardData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
