#ifndef GAME_AENEMYBEHAVIOUR_H
#define GAME_AENEMYBEHAVIOUR_H

#include "game/AAIBehaviour.h"
#include "game/ACharEntity.h"
#include "game/ACollisionFunctor.h"

class AAINavigator;
class AAISchedule;

// What enemies see through (OpenToshi's): the visible props, not the
// characters.
class AEnemyLOSCollisionFunctor : public ACollisionFunctor {
public:
    virtual TBOOL HitIgnorableObject(TUnk7F082750 *a_pObject);
    virtual ~AEnemyLOSCollisionFunctor();
};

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

// An enemy as this file needs it: AEnemy (include/game/AEnemy.h) as the
// subclass of ACharEntity it really is.
class AEnemyBehaviourOwner : public ACharEntity {
public:
    virtual TINT GetSquad(); // which of the manager's lists it is in
    virtual void Unk81();
    virtual TBOOL IsInvulnerable();
    virtual void Unk83();
    virtual void Unk84();
    virtual TINT GetMaxTasks();       // how many schedules are remembered
    virtual TFLOAT GetLeaderRange();  // how near it stays to its leader
    virtual TFLOAT GetFidgetFreq();
    virtual void Unk88();
    virtual void Unk89();
    virtual TBOOL Unk90();
    virtual TBOOL CanChangeEnemy();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual TFLOAT Unk108(); // how fast it comes out

    TVector4 Unk7F0CEC4C() __asm__("fn_7F0CEC4C");
    // Where it should go back to, VEC_ZERO for nowhere.
    TVector4 Unk7F0CEE68() __asm__("fn_7F0CEE68");
    TBOOL Unk7F0CE2A0(TINT a_iState) __asm__("fn_7F0CE2A0");
    // Gives it back to the enemy manager.
    void Unk7F0CC808() __asm__("fn_7F0CC808");
    // Whether it is on the way to the last point of its path; goes on to the next.
    TBOOL Unk7F0CEF48() __asm__("fn_7F0CEF48");
    void Unk7F0CEF04() __asm__("Unk7F0CEF04__6AEnemy");
    void Unk7F0CDBE8() __asm__("fn_7F0CDBE8");
    TBOOL HasFinishedTask(TINT a_eTask) const TSTRIPPED;

    TUINT8 m_aUnk170[0x20];
    TFLOAT m_fJumpTime; // 0x190
    TUINT8 m_aUnk194[0x8];
    TFLOAT m_fClosestEnemyDist; // 0x19C
};

inline TBOOL AEnemyBehaviourOwner::HasFinishedTask(TINT a_eTask) const { return m_eCurrentTask != a_eTask; }

// The behaviour of the enemies (OpenToshi's and Nicktoons Unite!'s), 0xF0
// bytes: which players they see and choose, their squad (the leader is the
// healthiest one near), the points around a player they attack from and the
// next schedule. Code in game/Unk7F0CF19C.cpp.
class AEnemyBehaviour : public AAIBehaviour {
public:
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

    virtual void Unk7F0C4B8C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C4B90();
    virtual TUINT32 Unk7F0C4B94() const;
    virtual void Unk7F0C4B9C(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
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

    virtual void Unk7F0D0E74(ABaseEntity *a_pEnemy, TBOOL a_bUnk);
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
    virtual void GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5,
                                  TFLOAT *a_pUnk6);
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
    void Unk7F0CFABC();
    void BeenHit(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    TBOOL Unk7F0CFFFC(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    void UpdateFrustration(TBOOL a_bReset);
    void ClearTasks();
    // How often a_eSchedule ran since it finished well; how many schedules
    // ago that was goes to a_pSince (-1: never).
    TINT Unk7F0D0410(TINT a_eSchedule, TINT *a_pSince);
    TBOOL Unk7F0D0668();
    TBOOL ShouldSelectNewEnemy(TBOOL a_bSelect);
    Enemy *SelectEnemyNode();
    Enemy *Unk7F0D1008();
    Enemy *Unk7F0D10F0();
    void Unk7F0D15CC(ACharEntity *a_pLeader);
    void SetLeader(ACharEntity *a_pLeader);
    TBOOL Unk7F0D1680();
    TBOOL IsNearLeader();
    void Unk7F0D17C0(ACharEntity *a_pMember);
    // Where the enemy (TNULL: the selected one) will be in a_fTime seconds,
    // from a_pFrom (TNULL: where it is).
    TVector4 GetEnemyPredictedPosition(ACharEntity *a_pEnemy, TFLOAT a_fTime, const TVector4 *a_pFrom);
    // A point beside the enemy (TNULL: the selected one) to attack from.
    TINT GetSurroundPoint(TVector4 &a_rvOutPoint, ABaseEntity *a_pEnemy, TFLOAT a_fDistance, TBOOL a_bCheckGround,
                          TBOOL a_bCheckView, TBOOL a_bCheckSpace, TBOOL a_bCheckFree, const TVector4 &a_rcDirection);
    TBOOL Unk7F0D1F7C(ABaseEntity *a_pEnemy, TVector4 &a_rvPoint, const TVector4 &a_rcSize, TBOOL a_bCheckView);
    // How many enemies fit around a player at a_rfDistance (-1.0f: becomes
    // the optimal range); even, at least 2.
    TINT GetNumSurroundPoints(TFLOAT &a_rfDistance, TFLOAT a_fWidth);
    TBOOL FaceEnemyPredictedPosition(TFLOAT a_fTime, TBOOL a_bInstant, ACharEntity *a_pEnemy);
    TBOOL CanSeeEnemy(ABaseEntity *a_pEnemy);
    AEnemyBehaviourOwner *GetEnemyOwner();
    TBOOL Unk7F0D2718();
    // Does nothing (it showed the points).
    void Unk7F0D2794(const TVector4 *a_pTarget, const TVector4 *a_pPoint, TINT a_iUnk1, TINT a_iUnk2);

    TBOOL HasLeader() const TSTRIPPED;
    TBOOL IsLeader() TSTRIPPED;
    void AddFollower(ACharEntity *a_pFollower) TSTRIPPED;
    void RemoveFollower(ACharEntity *a_pFollower) TSTRIPPED;

    // Made without an initialiser, so it's a common symbol in .sbss.
    static AEnemyLOSCollisionFunctor *ms_pLOSCollisionFunctor;

    AAISchedule *m_pSchedule;             // 0xD0
    AAINavigator *m_pNavigator;           // 0xD4
    ACharEntity *m_pLeader;               // 0xD8
    ACharEntity *m_pUnkDC;                // 0xDC: of its squad
    TINT m_iNumFollowers;                 // 0xE0
    TINT m_iSurroundResult;               // 0xE4: SURROUNDRESULT
    T2DList<AEnemyBehaviourTask> m_oTasks; // 0xE8: the latest first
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
