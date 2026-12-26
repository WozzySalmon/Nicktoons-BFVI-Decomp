#ifndef GAME_AROCKMONSTERBEHAVIOUR_H
#define GAME_AROCKMONSTERBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"
#include "game/ARockMonster.h"

// The data of the ARockMonster.
struct ARockMonsterData {
    const TCHAR *m_szName; // 0x0: the type's name, like "ARockMonster"; not read
    const TCHAR *m_szModelName; // 0x4
    TINT m_iMaxLife; // 0x8
    const TVector4 *m_pvHalfSize; // 0xC
    TFLOAT m_fVisualRange; // 0x10
    TFLOAT m_fWalkSpeed; // 0x14
    TFLOAT m_fRunSpeed; // 0x18
    TFLOAT m_fJumpSpeed; // 0x1C: when it jumps back
    TFLOAT m_fFleeRange; // 0x20
    TFLOAT m_fRecoilFactor; // 0x24
    TINT m_iMaxRecoils; // 0x28
    TFLOAT m_fQuicksandScale;
    TINT m_iMaxTasks; // 0x30
    TFLOAT m_fLOSMemoryTime; // 0x34
    TFLOAT m_fAttackedTimeOut; // 0x38
    TFLOAT m_fBeenAttackedTime; // 0x3C
    // Not read; they are between the same members in ACrustyArmouredData.
    TFLOAT m_fGotoAttackTimeLimit; // 0x40
    TFLOAT m_fGotoAttackTimeUpdate; // 0x44
    TFLOAT m_fFaceEnemyTime; // 0x48
    TINT m_iSelectEnemyType; // 0x4C
    TINT m_iMobBehaviourType; // 0x50
    TFLOAT m_afThreat[6]; // 0x54
    TINT m_iIdleType; // 0x6C
    TINT m_iAttackType; // 0x70
    TINT m_iAttackedType; // 0x74
    TFLOAT m_fFidgetFreq; // 0x78
    TFLOAT m_afUnused7C[2]; // 0x7C: 0.25, 0.25
    TINT m_iAttackDamage; // 0x84
    TINT m_iAttackRecoil; // 0x88
    TFLOAT m_fChooseAttackRange0Min; // 0x8C
    TFLOAT m_fChooseAttackRange0Max; // 0x90
    TFLOAT m_fAttackRange0Min; // 0x94
    TFLOAT m_fAttackRange0Max; // 0x98
    TFLOAT m_fAttackRangeOptimal0; // 0x9C
    TFLOAT m_fSwingRadius; // 0xA0
    TFLOAT m_fSwingEndTime; // 0xA4
    TFLOAT m_fSwingStartTime; // 0xA8
    TINT m_iJumpDamage; // 0xAC
    TINT m_iJumpRecoil; // 0xB0
    TFLOAT m_fChooseAttackRange2Min; // 0xB4
    TFLOAT m_fChooseAttackRange2Max; // 0xB8
    TFLOAT m_fAttackRange2Min; // 0xBC
    TFLOAT m_fAttackRange2Max; // 0xC0
    TFLOAT m_fAttackRangeOptimal2; // 0xC4
    TFLOAT m_fJumpExtra; // 0xC8
    TFLOAT m_fUnusedCC; // 0xCC: 2
    TFLOAT m_fAttackJumpSpeed; // 0xD0
};

// Its behaviour (code in game/ARockMonsterBehaviour.cpp).
class ARockMonsterBehaviour : public AEnemyBehaviour {
public:
    // GetCurrentAttackType
    enum {
        ATTACKTYPE_Swing,
        ATTACKTYPE_Jump = 2
    };

    ARockMonsterBehaviour(ABaseEntity *a_pEntity);
    virtual ~ARockMonsterBehaviour();
    virtual void ResetComponent();
    virtual void OnScheduleFinished(TINT a_eSchedule, TINT a_iResult);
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
    virtual TINT GetMobBehaviourType();

    TINT m_iNumRecoils; // 0xF0: since it was last left alone

    ARockMonsterData *GetData() const TSTRIPPED;
};

inline ARockMonsterData *ARockMonsterBehaviour::GetData() const { return (ARockMonsterData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/ARockMonsterSchedule.cpp).
class ARockMonsterSchedule : public AEnemySchedule {
public:
    ARockMonsterSchedule(ABaseEntity *a_pEntity);
    virtual ~ARockMonsterSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual void OnTaskFailed(TINT a_eTask);
    virtual void OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance);

    TVector4 m_vVelocity; // 0x50: on its way to the next point, VEC_ZERO when it's there

    ARockMonsterData *GetData() const TSTRIPPED;
};

inline ARockMonsterData *ARockMonsterSchedule::GetData() const { return (ARockMonsterData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
