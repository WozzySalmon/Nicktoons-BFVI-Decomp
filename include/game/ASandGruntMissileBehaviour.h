#ifndef GAME_ASANDGRUNTMISSILEBEHAVIOUR_H
#define GAME_ASANDGRUNTMISSILEBEHAVIOUR_H

#include "game/AEnemyTypeData.h"
#include "game/ASandGruntBehaviour.h"
#include "game/ASandGruntMissile.h"

// The data of an ASandGruntMissile.
struct ASandGruntMissileData : public AEnemyTypeData {
    TFLOAT m_fChooseAttackRangeMin; // 0x80
    TFLOAT m_fChooseAttackRangeMax; // 0x84
    TFLOAT m_fAttackRangeMin; // 0x88
    TFLOAT m_fAttackRangeMax; // 0x8C
    TFLOAT m_fAttackRangeOptimal; // 0x90
    TFLOAT m_fAttackRecoverTime; // 0x94
    TFLOAT m_fProjectileRadius; // 0x98: not read; it is between the same members in AVegieBruteData
    TFLOAT m_fProjectileSpeed; // 0x9C
};

// Its behaviour (code in game/ASandGruntMissileBehaviour.cpp).
class ASandGruntMissileBehaviour : public ASandGruntBehaviour {
public:
    ASandGruntMissileBehaviour(ABaseEntity *a_pEntity);
    virtual ~ASandGruntMissileBehaviour();
    virtual void SelectSchedule();
    virtual TFLOAT GetLOSMemoryTime();
    virtual TFLOAT GetAttackedTimeOut();
    virtual TFLOAT GetBeenAttackedTime();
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

    ASandGruntMissileData *GetData() const TSTRIPPED;
};

inline ASandGruntMissileData *ASandGruntMissileBehaviour::GetData() const { return (ASandGruntMissileData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/ASandGruntMissileSchedule.cpp).
class ASandGruntMissileSchedule : public ASandGruntSchedule {
public:
    enum {
        SANDGRUNTMISSILESCHEDULE_Reload = 40
    };

    enum {
        TASK_Reload = 39
    };

    ASandGruntMissileSchedule(ABaseEntity *a_pEntity);
    virtual ~ASandGruntMissileSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    static void InitialiseStatic();

    static const TScheduleTask ms_aReload[];

    ASandGruntMissileData *GetData() const TSTRIPPED;
};

inline ASandGruntMissileData *ASandGruntMissileSchedule::GetData() const { return (ASandGruntMissileData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
