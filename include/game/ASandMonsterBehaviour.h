#ifndef GAME_ASANDMONSTERBEHAVIOUR_H
#define GAME_ASANDMONSTERBEHAVIOUR_H

#include "game/ASandGruntBehaviour.h"
#include "game/ASandMonster.h"

// The data of the ASandMonster.
struct ASandMonsterData {
    const TCHAR *m_szName; // 0x0: the type's name, like "ASandMonster"; not read
    const TCHAR *m_szModelName;   // 0x04
    TINT m_iMaxLife;              // 0x08
    TFLOAT m_fStunTime;           // 0x0C
    TINT m_iUnused10;             // 0x10: 0
    const TVector4 *m_pvHalfSize; // 0x14
    TFLOAT m_fVisualRange;        // 0x18
    TFLOAT m_fWalkSpeed;          // 0x1C
    TFLOAT m_fRunSpeed;           // 0x20
    TFLOAT m_fRecoilFactor;       // 0x24
    TFLOAT m_fQuicksandScale;     // 0x28
    TINT m_iMaxTasks;             // 0x2C
    TFLOAT m_fLOSMemoryTime; // 0x30
    TFLOAT m_fAttackedTimeOut; // 0x34
    TFLOAT m_fBeenAttackedTime; // 0x38
    TFLOAT m_fGotoAttackTimeLimit; // 0x3C
    TFLOAT m_fGotoAttackTimeUpdate; // 0x40
    TFLOAT m_fFaceEnemyTime; // 0x44
    TINT m_iSelectEnemyType; // 0x48
    TINT m_iMobBehaviourType; // 0x4C
    TFLOAT m_afThreat[6]; // 0x50
    TINT m_iIdleType; // 0x68
    TINT m_iAttackType; // 0x6C
    TINT m_iAttackedType; // 0x70
    TFLOAT m_fFidgetFreq; // 0x74: not read; the other enemies have theirs here
    // How hard and how long a hit pushes it back while it blocks.
    TFLOAT m_fPushSpeed; // 0x78
    TFLOAT m_fPushTime; // 0x7C
    TINT m_iMaxHits; // 0x80: before it blocks
    TINT m_iJumpDamage; // 0x84
    TINT m_iJumpRecoil; // 0x88
    TFLOAT m_fChooseAttackRange0Min; // 0x8C
    TFLOAT m_fChooseAttackRange0Max; // 0x90
    TFLOAT m_fAttackRange0Min; // 0x94
    TFLOAT m_fAttackRange0Max; // 0x98
    TFLOAT m_fAttackRangeOptimal0; // 0x9C
    TFLOAT m_fAttackRecoverTime; // 0xA0
    TFLOAT m_fJumpRadius; // 0xA4: of its landing
    TFLOAT m_fJumpGravity; // 0xA8
    TFLOAT m_fJumpTimeScale; // 0xAC
    TFLOAT m_fJumpHeight; // 0xB0
    TFLOAT m_fTrapTime; // 0xB4
    TFLOAT m_fShakeOffTime; // 0xB8
    TFLOAT m_fShakeDelay; // 0xBC
    // Both 0 and not read; the first attack has its own before its ranges too.
    TINT m_iBreathDamage; // 0xC0
    TINT m_iBreathRecoil; // 0xC4
    TFLOAT m_fChooseAttackRange1Min; // 0xC8
    TFLOAT m_fChooseAttackRange1Max; // 0xCC
    TFLOAT m_fAttackRange1Min; // 0xD0
    TFLOAT m_fAttackRange1Max; // 0xD4
    TINT m_iUnusedD8; // 0xD8: 0
    TFLOAT m_fAttackRangeOptimal1; // 0xDC
};

// Its behaviour (code in game/ASandMonsterBehaviour.cpp).
class ASandMonsterBehaviour : public ASandGruntBehaviour {
public:
    // GetCurrentAttackType
    enum {
        ATTACKTYPE_Jump,
        ATTACKTYPE_Breath
    };

    ASandMonsterBehaviour(ABaseEntity *a_pEntity);
    virtual ~ASandMonsterBehaviour();
    virtual void OnScheduleFinished(TINT a_eSchedule, TINT a_iResult);
    virtual void SelectSchedule();
    virtual TFLOAT GetLOSMemoryTime();
    virtual TFLOAT GetAttackedTimeOut();
    virtual TFLOAT GetBeenAttackedTime();
    virtual TBOOL GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TBOOL GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TFLOAT GetAttackRangeOptimal();
    virtual TINT GetAttackTypeForRanges(TINT a_iRanges);
    virtual TINT GetSelectEnemyType();
    virtual ABaseEntity *SelectEnemy();
    virtual TINT GetIdleType();
    virtual TINT GetAttackType();
    virtual TINT GetAttackedType();
    virtual void GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor);
    virtual TINT GetMobBehaviourType();

    ASandMonsterData *GetData() const TSTRIPPED;
};

inline ASandMonsterData *ASandMonsterBehaviour::GetData() const { return (ASandMonsterData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/ASandMonsterSchedule.cpp).
class ASandMonsterSchedule : public ASandGruntSchedule {
public:
    enum {
        SANDMONSTERSCHEDULE_Stunned = 43,
        SANDMONSTERSCHEDULE_BlockMelee = 44
    };

    enum {
        TASK_Stunned = 40,
        TASK_BlockMelee = 41
    };

    ASandMonsterSchedule(ABaseEntity *a_pEntity);
    virtual ~ASandMonsterSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL CanScheduleInterrupt(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    static void InitialiseStatic();

    static const TScheduleTask ms_aStunned[];
    static const TScheduleTask ms_aBlockMelee[];

    ASandMonsterData *GetData() const TSTRIPPED;
};

inline ASandMonsterData *ASandMonsterSchedule::GetData() const { return (ASandMonsterData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
