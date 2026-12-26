#ifndef GAME_ACRUSTYARMOUREDBEHAVIOUR_H
#define GAME_ACRUSTYARMOUREDBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"
#include "game/ACrustyArmoured.h"
#include "game/APropCrustyShell.h"

// The data of an ACrustyArmoured.
struct ACrustyArmouredData {
    const TCHAR *m_szName; // 0x0: the type's name, like "ACrustyArmoured"; not read
    const TCHAR *m_szModelName;   // 0x04
    TINT m_iMaxLife;              // 0x08
    TINT m_iShellLife;            // 0x0C
    const TVector4 *m_pvHalfSize; // 0x10
    TFLOAT m_fVisualRange;        // 0x14
    TFLOAT m_fWalkSpeed;          // 0x18
    TFLOAT m_fRunSpeed;           // 0x1C
    TFLOAT m_fRecoilFactor;       // 0x20
    TINT m_iMaxTasks;             // 0x24
    TFLOAT m_fLOSMemoryTime; // 0x28
    TFLOAT m_fAttackedTimeOut; // 0x2C
    TFLOAT m_fBeenAttackedTime; // 0x30
    TFLOAT m_fGotoAttackTimeLimit; // 0x34
    TFLOAT m_fGotoAttackTimeUpdate; // 0x38
    TFLOAT m_fFaceEnemyTime; // 0x3C
    TINT m_iSelectEnemyType; // 0x40
    TINT m_iMaxMobSquadSize; // 0x44
    TFLOAT m_fWidthScale; // 0x48
    TINT m_iMobBehaviourType; // 0x4C
    TFLOAT m_afThreat[6]; // 0x50
    TINT m_iIdleType; // 0x68
    TINT m_iAttackType; // 0x6C
    TINT m_iAttackedType; // 0x70
    TFLOAT m_fShellRange; // 0x74: how far it looks for a shell
    TFLOAT m_fShellTime; // 0x78: until it looks for one again
    TFLOAT m_fShellDistance; // 0x7C
    TFLOAT m_fThrowChance; // 0x80
    TINT m_iAttackDamage; // 0x84
    TINT m_iAttackRecoil; // 0x88
    TFLOAT m_fChooseAttackRange0Min; // 0x8C
    TFLOAT m_fChooseAttackRange0Max; // 0x90
    TFLOAT m_fAttackRange0Min; // 0x94
    TFLOAT m_fAttackRange0Max; // 0x98
    TFLOAT m_fAttackRangeOptimal0; // 0x9C
    TFLOAT m_fAttackRecoverTime0; // 0xA0
    TFLOAT m_fJumpMin; // 0xA4
    TFLOAT m_fJumpMax; // 0xA8
    TFLOAT m_fJumpSpeed; // 0xAC
    TFLOAT m_fAttackRadius; // 0xB0
    TFLOAT m_fAttackMinDot; // 0xB4
    // The boomerang (AProjectileCrustyBoomerang).
    TINT m_iBoomerangDamage; // 0xB8
    TINT m_iBoomerangRecoil; // 0xBC
    TFLOAT m_fChooseAttackRange1Min; // 0xC0
    TFLOAT m_fChooseAttackRange1Max; // 0xC4
    TFLOAT m_fAttackRange1Min; // 0xC8
    TFLOAT m_fAttackRange1Max; // 0xCC
    TFLOAT m_fAttackRangeOptimal1; // 0xD0
    TFLOAT m_fAttackRecoverTime1; // 0xD4
    TFLOAT m_fBoomerangSide; // 0xD8: how fast it turns
    TFLOAT m_fBoomerangTurnSpeed; // 0xDC
    TFLOAT m_fBoomerangSpin; // 0xE0
    TFLOAT m_fBoomerangHeight; // 0xE4: how high it flies
    TFLOAT m_fBoomerangMinSpeed; // 0xE8: its lowest speed
    TFLOAT m_fBoomerangMaxSpeed; // 0xEC: its highest speed
    // The charge.
    TINT m_iChargeDamage; // 0xF0
    TINT m_iChargeRecoil; // 0xF4
    TINT m_iMaxCharges; // 0xF8
    TFLOAT m_fAttackRecoverTime2; // 0xFC
    TFLOAT m_fChargeDistanceMin; // 0x100
    TFLOAT m_fChargeDistanceMax; // 0x104
    TFLOAT m_fChargeSpeed; // 0x108
    TFLOAT m_fChargeAngle; // 0x10C: at most, to either side
    TFLOAT m_fChargeRadius; // 0x110
    TFLOAT m_fChargeMinDot; // 0x114
    // The shell when it explodes and when it is thrown off.
    TINT m_iShellDamage; // 0x118
    TINT m_iShellRecoil; // 0x11C
    TFLOAT m_fShellRadius; // 0x120
    TFLOAT m_fShellSpeedMin; // 0x124
    TFLOAT m_fShellSpeedMax; // 0x128
    TFLOAT m_fShellAngle; // 0x12C
    TFLOAT m_fShellLift; // 0x130
};

// Its behaviour (code in game/ACrustyArmouredBehaviour.cpp).
class ACrustyArmouredBehaviour : public AEnemyBehaviour {
public:
    // GetCurrentAttackType
    enum {
        ATTACKTYPE_Jump,
        ATTACKTYPE_Throw,
        ATTACKTYPE_Charge
    };

    ACrustyArmouredBehaviour(ABaseEntity *a_pEntity);
    virtual ~ACrustyArmouredBehaviour();
    virtual void OnScheduleFinished(TINT a_eSchedule, TINT a_iResult);
    virtual void SelectSchedule();
    virtual TINT ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange);
    virtual TFLOAT GetLOSMemoryTime();
    virtual TFLOAT GetAttackedTimeOut();
    virtual TFLOAT GetBeenAttackedTime();
    virtual TBOOL GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TBOOL GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TFLOAT GetAttackRangeOptimal();
    virtual TINT GetAttackTypeForRanges(TINT a_iRanges);
    virtual TINT GetSelectEnemyType();
    virtual TINT GetIdleType();
    virtual TINT GetAttackType();
    virtual TINT GetAttackedType();
    virtual void GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor);
    virtual TINT GetMaxMobSquadSize();
    virtual TINT GetSituation();
    virtual TINT GetMobBehaviourType();

    TINT m_iNumCharges; // 0xF0

    ACrustyArmouredData *GetData() const TSTRIPPED;
};

inline ACrustyArmouredData *ACrustyArmouredBehaviour::GetData() const { return (ACrustyArmouredData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/ACrustyArmouredSchedule.cpp).
class ACrustyArmouredSchedule : public AEnemySchedule {
public:
    enum {
        CRUSTYARMOUREDSCHEDULE_FindShell = 47
    };

    enum {
        TASK_GotoShell = 42,
        TASK_PickUpShell = 43
    };

    ACrustyArmouredSchedule(ABaseEntity *a_pEntity);
    virtual ~ACrustyArmouredSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    static void InitialiseStatic();

    static const TScheduleTask ms_aFindShell[];

    ACrustyArmouredData *GetData() const TSTRIPPED;
};

inline ACrustyArmouredData *ACrustyArmouredSchedule::GetData() const { return (ACrustyArmouredData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
