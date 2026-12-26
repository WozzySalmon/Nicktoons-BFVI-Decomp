#ifndef GAME_ATURFGRUNTMELEEBEHAVIOUR_H
#define GAME_ATURFGRUNTMELEEBEHAVIOUR_H

#include "game/AEnemyTypeData.h"
#include "game/AEnemySchedule.h"
#include "game/ATurfGruntBehaviour.h"

// The data of an ATurfGruntMelee.
struct ATurfGruntMeleeData : public AEnemyTypeData {
    TFLOAT m_fChooseAttackRangeMin; // 0x80
    TFLOAT m_fChooseAttackRangeMax; // 0x84
    TFLOAT m_fAttackRangeMin; // 0x88
    TFLOAT m_fAttackRangeMax; // 0x8C
    TFLOAT m_fAttackRangeOptimal; // 0x90
    TFLOAT m_fEruptionSpeed; // 0x94: not read here; from AOozeTurfGruntData
    TFLOAT m_fUnused98; // 0x98: 10
    TFLOAT m_fUnused9C; // 0x9C: 100
    TFLOAT m_fEruptionRange;
    TFLOAT m_fUnusedA4; // 0xA4: 0
    TFLOAT m_fMeleeRange; // 0xA8
    TFLOAT m_fMeleeMinDot; // 0xAC
};

// Its behaviour (code in game/ATurfGruntMeleeBehaviour.cpp).
class ATurfGruntMeleeBehaviour : public ATurfGruntBehaviour {
public:
    ATurfGruntMeleeBehaviour(ABaseEntity *a_pEntity);
    virtual ~ATurfGruntMeleeBehaviour();
    virtual TFLOAT GetLOSMemoryTime();
    virtual TFLOAT GetAttackedTimeOut();
    virtual TFLOAT GetBeenAttackedTime();
    virtual TBOOL GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TBOOL GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TFLOAT GetAttackRangeOptimal();
    virtual TINT GetSelectEnemyType();
    virtual TINT SelectIdleSchedule();
    virtual TINT SelectAttackSchedule();
    virtual TINT GetIdleType();
    virtual TINT GetAttackType();
    virtual TINT GetAttackedType();
    virtual void GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor);
    virtual TINT GetMaxMobSquadSize();
    virtual TINT GetMobBehaviourType();

    ATurfGruntMeleeData *GetData() const TSTRIPPED;
};

inline ATurfGruntMeleeData *ATurfGruntMeleeBehaviour::GetData() const { return (ATurfGruntMeleeData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/ATurfGruntMeleeSchedule.cpp).
class ATurfGruntMeleeSchedule : public AEnemySchedule {
public:
    ATurfGruntMeleeSchedule(ABaseEntity *a_pEntity);
    virtual ~ATurfGruntMeleeSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual void OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance);

    ATurfGruntMeleeData *GetData() const TSTRIPPED;
};

inline ATurfGruntMeleeData *ATurfGruntMeleeSchedule::GetData() const { return (ATurfGruntMeleeData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
