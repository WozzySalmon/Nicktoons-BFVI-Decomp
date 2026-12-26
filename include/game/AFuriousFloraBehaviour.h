#ifndef GAME_AFURIOUSFLORABEHAVIOUR_H
#define GAME_AFURIOUSFLORABEHAVIOUR_H

#include "game/AEnemyTypeData.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"

// The data of an AFuriousFlora.
struct AFuriousFloraData : public AEnemyTypeData {
    TFLOAT m_fChooseAttackRange0Min; // 0x80
    TFLOAT m_fChooseAttackRange0Max; // 0x84
    TFLOAT m_fAttackRange0Min; // 0x88
    TFLOAT m_fAttackRange0Max; // 0x8C
    TFLOAT m_fAttackRangeOptimal0; // 0x90
    TFLOAT m_fAttackRecoverTime0; // 0x94: not read, like the one at 0xB0;
    TFLOAT m_fAttackMinDot; // 0x98
    TFLOAT m_fChooseAttackRange1Min; // 0x9C
    TFLOAT m_fChooseAttackRange1Max; // 0xA0
    TFLOAT m_fAttackRange1Min; // 0xA4
    TFLOAT m_fAttackRange1Max; // 0xA8
    TFLOAT m_fAttackRangeOptimal1; // 0xAC
    TFLOAT m_fAttackRecoverTime1; // 0xB0: AVegieBruteData has both in these places
    TFLOAT m_fProjectileRadius;
    TFLOAT m_fProjectileSpeed; // 0xB8
    TINT m_iProjectileDamage; // 0xBC
    TINT m_iProjectileRecoil; // 0xC0
    TFLOAT m_fSeedPodRadius; // 0xC4
};

// Its behaviour (code in game/AFuriousFloraBehaviour.cpp).
class AFuriousFloraBehaviour : public AEnemyBehaviour {
public:
    // GetCurrentAttackType
    enum {
        ATTACKTYPE_Bite,
        ATTACKTYPE_Spit
    };

    AFuriousFloraBehaviour(ABaseEntity *a_pEntity);
    virtual ~AFuriousFloraBehaviour();
    virtual TINT ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange);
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

    AFuriousFloraData *GetData() const TSTRIPPED;
};

inline AFuriousFloraData *AFuriousFloraBehaviour::GetData() const { return (AFuriousFloraData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/AFuriousFloraSchedule.cpp).
class AFuriousFloraSchedule : public AEnemySchedule {
public:
    AFuriousFloraSchedule(ABaseEntity *a_pEntity);
    virtual ~AFuriousFloraSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);

    AFuriousFloraData *GetData() const TSTRIPPED;
};

inline AFuriousFloraData *AFuriousFloraSchedule::GetData() const { return (AFuriousFloraData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
