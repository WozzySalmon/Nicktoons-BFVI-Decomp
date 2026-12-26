#ifndef GAME_AOOZETURFGRUNTBEHAVIOUR_H
#define GAME_AOOZETURFGRUNTBEHAVIOUR_H

#include "game/AEnemyTypeData.h"
#include "game/ATurfGruntMeleeBehaviour.h"

// The data of an AOozeTurfGrunt.
struct AOozeTurfGruntData : public AEnemyTypeData {
    TFLOAT m_fChooseAttackRangeMin; // 0x80
    TFLOAT m_fChooseAttackRangeMax; // 0x84
    TFLOAT m_fAttackRangeMin; // 0x88
    TFLOAT m_fAttackRangeMax; // 0x8C
    TFLOAT m_fAttackRangeOptimal; // 0x90
    TFLOAT m_fEruptionSpeed; // 0x94
    TFLOAT m_fUnused98; // 0x98: 10
    TFLOAT m_fUnused9C; // 0x9C: 100
    TFLOAT m_fEruptionRange; // 0xA0: not read here; from ATurfGruntMeleeData
    TFLOAT m_fUnusedA4; // 0xA4: 0
    TFLOAT m_fMeleeRange; // 0xA8
    TFLOAT m_fMeleeMinDot; // 0xAC
};

// Its behaviour (code in game/AOozeTurfGruntBehaviour.cpp).
class AOozeTurfGruntBehaviour : public ATurfGruntMeleeBehaviour {
public:
    AOozeTurfGruntBehaviour(ABaseEntity *a_pEntity);
    virtual ~AOozeTurfGruntBehaviour();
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

    AOozeTurfGruntData *GetData() const TSTRIPPED;
};

inline AOozeTurfGruntData *AOozeTurfGruntBehaviour::GetData() const { return (AOozeTurfGruntData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/AOozeTurfGruntSchedule.cpp).
class AOozeTurfGruntSchedule : public ATurfGruntMeleeSchedule {
public:
    AOozeTurfGruntSchedule(ABaseEntity *a_pEntity);
    virtual ~AOozeTurfGruntSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);

    AOozeTurfGruntData *GetData() const TSTRIPPED;
};

inline AOozeTurfGruntData *AOozeTurfGruntSchedule::GetData() const { return (AOozeTurfGruntData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
