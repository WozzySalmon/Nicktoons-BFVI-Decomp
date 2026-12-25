#ifndef GAME_AOOZESANDGRUNTBEHAVIOUR_H
#define GAME_AOOZESANDGRUNTBEHAVIOUR_H

#include "game/AEnemyTypeData.h"
#include "game/ASandGruntMissileBehaviour.h"

// The data of an AOozeSandGrunt.
struct AOozeSandGruntData : public AEnemyTypeData {
    TFLOAT m_fChooseAttackRangeMin; // 0x80
    TFLOAT m_fChooseAttackRangeMax; // 0x84
    TFLOAT m_fAttackRangeMin; // 0x88
    TFLOAT m_fAttackRangeMax; // 0x8C
    TFLOAT m_fAttackRangeOptimal; // 0x90
    TFLOAT m_fAttackRecoverTime; // 0x94
};

// Its behaviour (code in game/AOozeSandGruntBehaviour.cpp).
class AOozeSandGruntBehaviour : public ASandGruntMissileBehaviour {
public:
    AOozeSandGruntBehaviour(ABaseEntity *a_pEntity);
    virtual ~AOozeSandGruntBehaviour();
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

    AOozeSandGruntData *GetData() const TSTRIPPED;
};

inline AOozeSandGruntData *AOozeSandGruntBehaviour::GetData() const { return (AOozeSandGruntData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/AOozeSandGruntSchedule.cpp).
class AOozeSandGruntSchedule : public ASandGruntMissileSchedule {
public:
    AOozeSandGruntSchedule(ABaseEntity *a_pEntity);
    virtual ~AOozeSandGruntSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    AOozeSandGruntData *GetData() const TSTRIPPED;
};

inline AOozeSandGruntData *AOozeSandGruntSchedule::GetData() const { return (AOozeSandGruntData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
