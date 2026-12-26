#ifndef GAME_ADAMNBIRDBEHAVIOUR_H
#define GAME_ADAMNBIRDBEHAVIOUR_H

#include "game/AEnemyTypeData.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"

// The data of an ADamnBird.
struct ADamnBirdData : public AEnemyTypeData {
    TINT m_iPeckRecoil; // 0x80: the damage is at 0x7C
    TFLOAT m_fChooseAttackRangeMin; // 0x84
    TFLOAT m_fChooseAttackRangeMax; // 0x88
    TFLOAT m_fAttackRangeMin; // 0x8C
    TFLOAT m_fAttackRangeMax; // 0x90
    TFLOAT m_fAttackRangeOptimal; // 0x94
    TFLOAT m_fAttackRecoverTime; // 0x98: not read; from AInsectGuardData
    TFLOAT m_fPeckMinDot; // 0x9C
};

// Its behaviour (code in game/ADamnBirdBehaviour.cpp).
class ADamnBirdBehaviour : public AEnemyBehaviour {
public:
    ADamnBirdBehaviour(ABaseEntity *a_pEntity);
    virtual ~ADamnBirdBehaviour();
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

    ADamnBirdData *GetData() const TSTRIPPED;
};

inline ADamnBirdData *ADamnBirdBehaviour::GetData() const { return (ADamnBirdData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/ADamnBirdSchedule.cpp).
class ADamnBirdSchedule : public AEnemySchedule {
public:
    ADamnBirdSchedule(ABaseEntity *a_pEntity);
    virtual ~ADamnBirdSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);

    ADamnBirdData *GetData() const TSTRIPPED;
};

inline ADamnBirdData *ADamnBirdSchedule::GetData() const { return (ADamnBirdData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
