#ifndef GAME_ASANDGRUNTMELEEBEHAVIOUR_H
#define GAME_ASANDGRUNTMELEEBEHAVIOUR_H

#include "game/AEnemyTypeData.h"
#include "game/ASandGruntBehaviour.h"
#include "game/ASandGruntMelee.h"

// The data of an ASandGruntMelee.
struct ASandGruntMeleeData : public AEnemyTypeData {
    TFLOAT m_fChooseAttackRangeMin; // 0x80
    TFLOAT m_fChooseAttackRangeMax; // 0x84
    TFLOAT m_fAttackRangeMin; // 0x88
    TFLOAT m_fAttackRangeMax; // 0x8C
    TFLOAT m_fAttackRangeOptimal; // 0x90
    TFLOAT m_fAttackRecoverTime; // 0x94
    TFLOAT m_fAttackMinDot; // 0x98
};

// Its behaviour (code in game/ASandGruntMeleeBehaviour.cpp).
class ASandGruntMeleeBehaviour : public ASandGruntBehaviour {
public:
    ASandGruntMeleeBehaviour(ABaseEntity *a_pEntity);
    virtual ~ASandGruntMeleeBehaviour();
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

    ASandGruntMeleeData *GetData() const TSTRIPPED;
};

inline ASandGruntMeleeData *ASandGruntMeleeBehaviour::GetData() const { return (ASandGruntMeleeData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/ASandGruntMeleeSchedule.cpp).
class ASandGruntMeleeSchedule : public ASandGruntSchedule {
public:
    ASandGruntMeleeSchedule(ABaseEntity *a_pEntity);
    virtual ~ASandGruntMeleeSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    ASandGruntMeleeData *GetData() const TSTRIPPED;
};

inline ASandGruntMeleeData *ASandGruntMeleeSchedule::GetData() const { return (ASandGruntMeleeData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
