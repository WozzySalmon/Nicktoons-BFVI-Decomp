#ifndef GAME_AENEMYBEHAVIOUR_H
#define GAME_AENEMYBEHAVIOUR_H

#include "game/AAIBehaviour.h"
#include "game/ACharEntity.h"
#include "game/AEnemy.h"
#include "game/ACollisionFunctor.h"

class AAINavigator;
class AAISchedule;
class AEnemyLOSCollisionFunctor;

// A schedule the enemy ran and how it ended.
class AEnemyBehaviourTask : public T2DList<AEnemyBehaviourTask>::Node {
public:
    // m_eState
    enum STATE {
        STATE_Running,
        STATE_Finished,
        STATE_Failed
    };

    AEnemyBehaviourTask() : m_eSchedule(-1), m_eState(STATE_Failed) {}
    // Empty, but it makes DeleteAll test each task for TNULL.
    ~AEnemyBehaviourTask() {}

    void Reset()
    {
        m_eSchedule = -1;
        m_eState = STATE_Failed;
    }

    TINT m_eSchedule; // 0x8
    TINT m_eState;    // 0xC
};

// The behaviour of the enemies (OpenToshi's and Nicktoons Unite!'s), 0xF0
// bytes: which players they see and choose, their squad (the leader is the
// healthiest one near), the points around a player they attack from and the
// next schedule. Code in game/AEnemyBehaviour.cpp.
class AEnemyBehaviour : public AAIBehaviour {
public:
    // GetAttackType and GetAttackedType: what it does about an enemy, and when it was hit
    enum {
        REACTION_None,
        REACTION_Attack,
        REACTION_Stare,
        REACTION_Taunt,
        REACTION_Flee,
        REACTION_Patrol = 9
    };

    // GetIdleType
    enum {
        IDLETYPE_Stand,
        IDLETYPE_Patrol,
        IDLETYPE_Fidget,
        IDLETYPE_FidgetOrPatrol
    };

    // GetSituation
    enum {
        SITUATION_Idle,
        SITUATION_Attacked,
        SITUATION_Attack
    };

    // m_iSurroundResult, what GetSurroundPoint returns
    enum SURROUNDRESULT {
        SURROUNDRESULT_None = -1,
        SURROUNDRESULT_Found,
        SURROUNDRESULT_NotThisFrame,
        SURROUNDRESULT_NoPoint = 3,
        SURROUNDRESULT_NoEnemy
    };

    AEnemyBehaviour(ABaseEntity *a_pEntity);
    virtual ~AEnemyBehaviour();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ResetComponent();
    virtual TUINT32 IsEnabled() const;
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual void OnScheduleStarted(TINT a_eSchedule);
    virtual void OnScheduleFinished(TINT a_eSchedule, TINT a_iResult);
    virtual void SelectSchedule();
    virtual void UpdateEnvironment();
    virtual void OnDeath();
    virtual void SetSelectedEnemy(ABaseEntity *a_pEnemy);
    virtual TBOOL IsEnemy(ABaseEntity *a_pEntity);
    virtual void OnEnemyInSight(Enemy *a_pEnemy);
    virtual void JustBeenAttacked(ABaseEntity *a_pAttacker);
    virtual ACollisionFunctor *GetLOSCollisionFunctor();
    virtual TFLOAT CalculateEnemyThreat(Enemy *a_pEnemy, TFLOAT a_fMaxDistance, TFLOAT a_fMaxFrustration);
    virtual void AddedNewEnemy(Enemy *a_pEnemy);
    virtual TBOOL GetAttackPoint(ABaseEntity *a_pEntity, TVector4 *a_pPoint, TFLOAT a_fGroundDistance);

    virtual void ChangeSelectedEnemy(ABaseEntity *a_pEnemy, TBOOL a_bUnused);
    // How enemies are chosen: 1 and 2 in a squad with a leader, 3 only the
    // ones no other enemy has.
    virtual TINT GetSelectEnemyType();
    virtual ABaseEntity *SelectEnemy();
    virtual TINT SelectIdleSchedule();
    virtual TINT SelectAttackSchedule();
    virtual TINT SelectAttackedSchedule();
    virtual TINT GetIdleType() = 0;
    virtual TINT GetAttackType() = 0;
    virtual TINT GetAttackedType() = 0;
    virtual void GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor,
                                  TFLOAT *a_pTargetFactor);
    virtual TINT GetMaxMobSquadSize();
    // 0 idle, 1 just attacked, 2 with an enemy
    virtual TINT GetSituation();
    // 1 the least and 2 the most threatening enemy, else the closest
    virtual TINT GetMobBehaviourType();

    // Does nothing.
    void Unk7F0CF250();
    static void InitialiseStatic();
    static void DeinitialiseStatic();
    static void PauseForCutscene(TBOOL a_bPause);

    void UpdateEnemyList(TFLOAT a_fDeltaTime);
    void ChooseLeader();
    void BeenHit(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    TBOOL IsHitByMonsterJump(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    void UpdateFrustration(TBOOL a_bReset);
    void ClearTasks();
    // How often a_eSchedule ran since it finished well; how many schedules
    // ago that was goes to a_pSince (-1: never).
    TINT GetNumFinished(TINT a_eSchedule, TINT *a_pSince);
    TBOOL CanChooseSchedule();
    TBOOL ShouldSelectNewEnemy(TBOOL a_bSelect);
    Enemy *SelectEnemyNode();
    Enemy *GetFreeEnemy();
    Enemy *GetSquadEnemy();
    void RemoveLeader(ACharEntity *a_pLeader);
    void SetLeader(ACharEntity *a_pLeader);
    TBOOL IsInLeaderRange();
    TBOOL IsNearLeader();
    void SetSquadMember(ACharEntity *a_pMember);
    // Where the enemy (TNULL: the selected one) will be in a_fTime seconds,
    // from a_pFrom (TNULL: where it is).
    TVector4 GetEnemyPredictedPosition(ACharEntity *a_pEnemy, TFLOAT a_fTime, const TVector4 *a_pFrom);
    // A point beside the enemy (TNULL: the selected one) to attack from.
    TINT GetSurroundPoint(TVector4 &a_rvOutPoint, ABaseEntity *a_pEnemy, TFLOAT a_fDistance, TBOOL a_bCheckGround,
                          TBOOL a_bCheckView, TBOOL a_bCheckSpace, TBOOL a_bCheckFree, const TVector4 &a_rcDirection);
    TBOOL GetGroundPoint(ABaseEntity *a_pEnemy, TVector4 &a_rvPoint, const TVector4 &a_rcSize, TBOOL a_bCheckView);
    // How many enemies fit around a player at a_rfDistance (-1.0f: becomes
    // the optimal range); even, at least 2.
    TINT GetNumSurroundPoints(TFLOAT &a_rfDistance, TFLOAT a_fWidth);
    TBOOL FaceEnemyPredictedPosition(TFLOAT a_fTime, TBOOL a_bInstant, ACharEntity *a_pEnemy);
    TBOOL CanSeeEnemy(ABaseEntity *a_pEnemy);
    AEnemy *GetEnemyOwner();
    TBOOL WorksInSquad();
    // Does nothing (it showed the points).
    void Unk7F0D2794(const TVector4 *a_pTarget, const TVector4 *a_pPoint, TINT a_iUnused1, TINT a_iUnused2);

    TBOOL HasLeader() const TSTRIPPED;
    TBOOL IsLeader() TSTRIPPED;
    void AddFollower(ACharEntity *a_pFollower) TSTRIPPED;
    void RemoveFollower(ACharEntity *a_pFollower) TSTRIPPED;

    // Made without an initialiser, so it's a common symbol in .sbss.
    static AEnemyLOSCollisionFunctor *ms_pLOSCollisionFunctor;

    AAISchedule *m_pSchedule;             // 0xD0
    AAINavigator *m_pNavigator;           // 0xD4
    ACharEntity *m_pLeader;               // 0xD8
    ACharEntity *m_pSquadMember;                // 0xDC: of its squad
    TINT m_iNumFollowers;                 // 0xE0
    TINT m_iSurroundResult;               // 0xE4: SURROUNDRESULT
    T2DList<AEnemyBehaviourTask> m_oTasks; // 0xE8: the latest first
};

// What enemies see through (OpenToshi's): the visible props, not the
// characters.
class AEnemyLOSCollisionFunctor : public ACollisionFunctor {
public:
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
    virtual ~AEnemyLOSCollisionFunctor();
};

inline TBOOL AEnemyBehaviour::HasLeader() const
{
    return m_pLeader != TNULL;
}

inline TBOOL AEnemyBehaviour::IsLeader()
{
    return GetEnemyOwner() == m_pLeader;
}

inline void AEnemyBehaviour::AddFollower(ACharEntity *a_pFollower)
{
    m_iNumFollowers++;
}

inline void AEnemyBehaviour::RemoveFollower(ACharEntity *a_pFollower)
{
    m_iNumFollowers--;
}

#endif
