#ifndef GAME_AVEGIEBRUTEBEHAVIOUR_H
#define GAME_AVEGIEBRUTEBEHAVIOUR_H

#include "game/AFuriousFloraBehaviour.h"

// The data of an AVegieBrute.
struct AVegieBruteData {
    const TCHAR *m_szName; // 0x0: the type's name, like "AVegieBrute"; not read
    const TCHAR *m_szModelName; // 0x4
    TINT m_iMaxLife; // 0x8
    const TVector4 *m_pvHalfSize; // 0xC
    TFLOAT m_fVisualRange; // 0x10
    TFLOAT m_fWalkSpeed; // 0x14
    TFLOAT m_fRunSpeed; // 0x18
    TFLOAT m_fRecoilFactor; // 0x1C
    TINT m_iMaxRecoils; // 0x20
    TINT m_iMaxTasks; // 0x24
    TFLOAT m_fLOSMemoryTime; // 0x28
    TFLOAT m_fAttackedTimeOut; // 0x2C
    TFLOAT m_fBeenAttackedTime; // 0x30
    // Not read; they are between the same members in ACrustyArmouredData.
    TFLOAT m_fGotoAttackTimeLimit; // 0x34
    TFLOAT m_fGotoAttackTimeUpdate; // 0x38
    TFLOAT m_fFaceEnemyTime; // 0x3C
    TFLOAT m_fLeaderRange; // 0x40
    TINT m_iSelectEnemyType; // 0x44
    TINT m_iMaxMobSquadSize; // 0x48
    TFLOAT m_fWidthScale; // 0x4C
    TINT m_iMobBehaviourType; // 0x50
    TFLOAT m_afThreat[6]; // 0x54
    TINT m_iIdleType; // 0x6C
    TINT m_iAttackType; // 0x70
    TINT m_iAttackedType; // 0x74
    TFLOAT m_fFidgetFreq; // 0x78: not read; the other enemies have theirs here
    TINT m_iAttackDamage; // 0x7C
    TINT m_iAttackRecoil; // 0x80
    TFLOAT m_fChooseAttackRange0Min; // 0x84
    TFLOAT m_fChooseAttackRange0Max; // 0x88
    TFLOAT m_fAttackRange0Min; // 0x8C
    TFLOAT m_fAttackRange0Max; // 0x90
    TFLOAT m_fAttackRangeOptimal0; // 0x94
    TFLOAT m_fAttackRecoverTime0; // 0x98
    TFLOAT m_fAttackMinDot; // 0x9C
    TFLOAT m_fChooseAttackRange1Min; // 0xA0
    TFLOAT m_fChooseAttackRange1Max; // 0xA4
    TFLOAT m_fAttackRange1Min; // 0xA8
    TFLOAT m_fAttackRange1Max; // 0xAC
    TFLOAT m_fAttackRangeOptimal1; // 0xB0
    TFLOAT m_fAttackRecoverTime1; // 0xB4
    TFLOAT m_fProjectileRadius;
    TFLOAT m_fProjectileSpeed; // 0xBC
    TINT m_iProjectileDamage; // 0xC0
    TINT m_iProjectileRecoil; // 0xC4
    TFLOAT m_fSeedPodRadius; // 0xC8
    TINT m_iCounterDamage; // 0xCC
    TINT m_iCounterRecoil; // 0xD0
    TFLOAT m_fUnusedD4; // 0xD4: 0
    TFLOAT m_fCounterRange; // 0xD8
    TFLOAT m_fAttackRecoverTime2; // 0xDC
    TFLOAT m_fCounterMinDot; // 0xE0
};

// Its behaviour (code in game/AVegieBruteBehaviour.cpp).
class AVegieBruteBehaviour : public AFuriousFloraBehaviour {
public:
    // GetCurrentAttackType
    enum {
        ATTACKTYPE_Bite,
        ATTACKTYPE_Spit,
        ATTACKTYPE_Counter
    };

    AVegieBruteBehaviour(ABaseEntity *a_pEntity);
    virtual ~AVegieBruteBehaviour();
    virtual void ResetComponent();
    virtual TINT ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange);
    virtual void JustBeenAttacked(ABaseEntity *a_pAttacker);
    virtual void BeenAttackedTimedout();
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

    TINT m_iNumRecoils; // 0xF0: since it was last left alone

    AVegieBruteData *GetData() const TSTRIPPED;
};

inline AVegieBruteData *AVegieBruteBehaviour::GetData() const { return (AVegieBruteData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/AVegieBruteSchedule.cpp).
class AVegieBruteSchedule : public AFuriousFloraSchedule {
public:
    enum {
        VEGIEBRUTESCHEDULE_BlockCounter = 50
    };

    enum {
        TASK_BlockCounter = 44
    };

    AVegieBruteSchedule(ABaseEntity *a_pEntity);
    virtual ~AVegieBruteSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual TFLOAT GetAttackRecoverTime();

    ACharEntity *GetVegieBrute() const;
    static void InitialiseStatic();

    static const TScheduleTask ms_aBlockCounter[];

    AVegieBruteData *GetData() const TSTRIPPED;
};

inline AVegieBruteData *AVegieBruteSchedule::GetData() const { return (AVegieBruteData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
