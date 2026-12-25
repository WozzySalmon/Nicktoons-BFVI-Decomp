#ifndef GAME_AVOLCANICGRUNTMISSILEBEHAVIOUR_H
#define GAME_AVOLCANICGRUNTMISSILEBEHAVIOUR_H

#include "game/AEnemyTypeData.h"
#include "game/ASandGruntMissileBehaviour.h"

// The data of an AVolcanicGruntMissile.
struct AVolcanicGruntMissileData : public AEnemyTypeData {
    TFLOAT m_fChooseAttackRangeMin; // 0x80
    TFLOAT m_fChooseAttackRangeMax; // 0x84
    TFLOAT m_fAttackRangeMin; // 0x88
    TFLOAT m_fAttackRangeMax; // 0x8C
    TFLOAT m_fAttackRangeOptimal; // 0x90
    TFLOAT m_fAttackRecoverTime; // 0x94
};

// Its behaviour (code in game/AVolcanicGruntMissileBehaviour.cpp).
class AVolcanicGruntMissileBehaviour : public ASandGruntMissileBehaviour {
public:
    AVolcanicGruntMissileBehaviour(ABaseEntity *a_pEntity);
    virtual ~AVolcanicGruntMissileBehaviour();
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

    AVolcanicGruntMissileData *GetData() const TSTRIPPED;
};

inline AVolcanicGruntMissileData *AVolcanicGruntMissileBehaviour::GetData() const { return (AVolcanicGruntMissileData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/AVolcanicGruntMissileSchedule.cpp).
class AVolcanicGruntMissileSchedule : public ASandGruntMissileSchedule {
public:
    AVolcanicGruntMissileSchedule(ABaseEntity *a_pEntity);
    virtual ~AVolcanicGruntMissileSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    AVolcanicGruntMissileData *GetData() const TSTRIPPED;
};

inline AVolcanicGruntMissileData *AVolcanicGruntMissileSchedule::GetData() const { return (AVolcanicGruntMissileData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
