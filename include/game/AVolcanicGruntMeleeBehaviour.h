#ifndef GAME_AVOLCANICGRUNTMELEEBEHAVIOUR_H
#define GAME_AVOLCANICGRUNTMELEEBEHAVIOUR_H

#include "game/AEnemyTypeData.h"
#include "game/ASandGruntMeleeBehaviour.h"

// The data of an AVolcanicGruntMelee.
struct AVolcanicGruntMeleeData : public AEnemyTypeData {
    TFLOAT m_fChooseAttackRangeMin; // 0x80
    TFLOAT m_fChooseAttackRangeMax; // 0x84
    TFLOAT m_fAttackRangeMin; // 0x88
    TFLOAT m_fAttackRangeMax; // 0x8C
    TFLOAT m_fAttackRangeOptimal; // 0x90
    TFLOAT m_fAttackRecoverTime; // 0x94
    TFLOAT m_fAttackMinDot; // 0x98
};

// Its behaviour (code in game/AVolcanicGruntMeleeBehaviour.cpp).
class AVolcanicGruntMeleeBehaviour : public AEnemyBehaviour {
public:
    AVolcanicGruntMeleeBehaviour(ABaseEntity *a_pEntity);
    virtual ~AVolcanicGruntMeleeBehaviour();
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

    AVolcanicGruntMeleeData *GetData() const TSTRIPPED;
};

inline AVolcanicGruntMeleeData *AVolcanicGruntMeleeBehaviour::GetData() const { return (AVolcanicGruntMeleeData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/AVolcanicGruntMeleeSchedule.cpp).
class AVolcanicGruntMeleeSchedule : public ASandGruntMeleeSchedule {
public:
    AVolcanicGruntMeleeSchedule(ABaseEntity *a_pEntity);
    virtual ~AVolcanicGruntMeleeSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    AVolcanicGruntMeleeData *GetData() const TSTRIPPED;
};

inline AVolcanicGruntMeleeData *AVolcanicGruntMeleeSchedule::GetData() const { return (AVolcanicGruntMeleeData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
