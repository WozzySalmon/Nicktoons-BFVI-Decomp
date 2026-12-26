#ifndef GAME_AAIBEHAVIOUR_H
#define GAME_AAIBEHAVIOUR_H

#include "game/ABaseEntity.h"
#include "game/AEntityComponent.h"
#include "toshi/T2DList.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/T2SortedList.h"
#include "toshi/TVector4.h"

class ACharEntity;
class ACollisionFunctor;
class ACollisionObject;

// The base of the AI behaviours (OpenToshi's; abstract), 0xD0 bytes: the
// known enemies of the character (m_oEnemies), the selected one and the
// timers of the last attack; picks the next schedule (AAISchedule). Code in
// game/AAIBehaviour.cpp.
class AAIBehaviour : public AEntityComponent {
public:
    // The kinds of attacks (GetCurrentAttackType). Some enemies have their own names
    enum {
        ATTACKTYPE_None = -1,
        ATTACKTYPE_Melee,
        ATTACKTYPE_Ranged,
        ATTACKTYPE_Special
    };

    enum {
        MAX_ENEMIES = 5
    };

    // m_uiFlags
    enum {
        FLAG_EnemyInSight = 1,
        FLAG_HasEnemies = 2,  // m_oEnemies isn't empty
        FLAG_BeenAttacked = 4 // just been attacked (JustBeenAttacked)
    };

    // A known enemy (0x1C bytes, from m_oEnemyPool).
    struct Enemy : public T2DList<Enemy>::Node {
        // m_oEnemies is sorted by threat, the highest first.
        struct SortResults {
            TINT operator()(const Enemy &a_rcVal1, const Enemy &a_rcVal2) const
            {
                if (a_rcVal1.m_fThreatRating > a_rcVal2.m_fThreatRating)
                    return -1;
                TBOOL bLess = a_rcVal1.m_fThreatRating < a_rcVal2.m_fThreatRating;
                return bLess;
            }
        };

        Enemy() : m_pEnemy(TNULL), m_fLostTime(0.0f), m_fThreatRating(0.0f), m_fDistance(0.0f), m_fFrustration(0.0f) {}

        ABaseEntity *m_pEnemy;  // 0x08
        TFLOAT m_fLostTime;     // 0x0C: out of sight or range for that long
        TFLOAT m_fThreatRating; // 0x10
        TFLOAT m_fDistance;     // 0x14: from the owner when it was added
        TFLOAT m_fFrustration;  // 0x18
    };

    typedef T2SortedList<Enemy, T2DList<Enemy>, Enemy::SortResults> EnemyList;

    AAIBehaviour(ABaseEntity *a_pEntity);
    virtual ~AAIBehaviour();

    virtual void Tick(TFLOAT a_fDeltaTime); // OpenToshi's Tick
    virtual void ResetComponent();                    // OpenToshi's ResetComponent
    virtual void OnScheduleStarted(TINT a_eSchedule) {}
    virtual void OnScheduleFinished(TINT a_eSchedule, TINT a_iResult);
    virtual void SelectSchedule() = 0;
    virtual void UpdateEnvironment() {}
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) {} // HandleEntityIO
    virtual void OnDeath() {}
    virtual void SetSelectedEnemy(ABaseEntity *a_pEnemy) { m_pSelectedEnemy = a_pEnemy; }
    virtual TBOOL IsEnemy(ABaseEntity *a_pEntity) = 0;
    // The attack type for a_rcPosition (-1: none), from the ranges it is in:
    // the ones to choose an attack with a_bChooseRange, else the attacks'
    // own. Kept in m_iAttackType with a_bSet.
    virtual TINT ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange);
    // Moves a_pPosition onto the ground below it (a_fDistance at most).
    virtual TBOOL EntityGroundPosition(TVector4 *a_pPosition, TFLOAT a_fDistance, ACollisionObject *a_pIgnore, TINT a_iUnused);
    virtual void UpdateMemory(TFLOAT a_fDeltaTime);
    virtual TBOOL CustomizedUpdateEnvironment(TINT a_iUnused) { return TFALSE; }
    // Told of each known enemy that is in sight.
    virtual void OnEnemyInSight(Enemy *a_pEnemy) {}
    virtual void JustBeenAttacked(ABaseEntity *a_pAttacker);
    virtual void BeenAttackedTimedout();
    virtual ACollisionFunctor *GetLOSCollisionFunctor() { return TNULL; }
    virtual TFLOAT GetLOSMemoryTime() { return 2.0f; }
    virtual TFLOAT GetAttackedTimeOut() { return 0.3f; }
    virtual TFLOAT GetBeenAttackedTime() { return 3.5f; }
    virtual TFLOAT CalculateEnemyThreat(Enemy *a_pEnemy, TFLOAT a_fMaxDistance, TFLOAT a_fMaxFrustration);
    virtual void AddedNewEnemy(Enemy *a_pEnemy) {}
    virtual TBOOL GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TBOOL GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TFLOAT GetAttackRangeOptimal();
    // The attack type for the ranges (a bit for each type) the enemy is in.
    virtual TINT GetAttackTypeForRanges(TINT a_iRanges);
    // Where to attack a_pEntity: its position, for a character in the air
    // the ground below it.
    virtual TBOOL GetAttackPoint(ABaseEntity *a_pEntity, TVector4 *a_pPoint, TFLOAT a_fGroundDistance);

    // The closest known enemy: by its current distance (a_bCurrent) or by
    // the stored one; TNULL without one.
    ABaseEntity *GetClosestEnemy(TBOOL a_bCurrent);
    Enemy *GetClosestEnemyNode(TBOOL a_bCurrent);
    TBOOL IsKnownEnemy(ABaseEntity *a_pEntity);
    void AddToEnemyList(ABaseEntity *a_pEntity);
    void RemoveFromEnemyList(Enemy *a_pEnemy);
    void ClearEnemyList();
    Enemy *FindInEnemyList(ABaseEntity *a_pEntity);
    ACharEntity *GetCharOwner();
    // The squared distance, -1.0f without an enemy.
    TFLOAT GetDistanceSqToClosestEnemy(TBOOL a_bCurrent);
    TFLOAT GetDistanceSqTo(ABaseEntity *a_pEntity);
    // Is a_rcPosition in the range of an attack (-1: m_iAttackType)?
    TBOOL WithinAttackRange(const TVector4 &a_rcPosition, TINT a_iAttackType);
    // The same check with a given range (no range: both -1).
    TBOOL WithinRange(const TVector4 &a_rcPosition, TFLOAT a_fMin, TFLOAT a_fMax);
    TBOOL FaceSelectedEnemy(TBOOL a_bUnused); // a_bUnk isn't used
    // Turns the owner to a_pEntity: at once (the motor) or through the
    // navigator.
    TBOOL FaceEntity(ABaseEntity *a_pEntity, TBOOL a_bInstant);
    // The point at the optimal attack range from the selected enemy, on the
    // owner's side.
    TBOOL GetOptimalAttackPosition(TVector4 &a_rvOutPosition);
    TBOOL HasEnemies() const;

    ABaseEntity *GetSelectedEnemy() const TSTRIPPED;
    TINT GetCurrentAttackType() const TSTRIPPED;
    void SetCurrentAttackType(TINT a_iAttackType) TSTRIPPED;

protected:
    ABaseEntity *GetEntity() const TSTRIPPED;
    TBOOL IsFlagged(TUINT a_uiFlag) const TSTRIPPED;

    TFLOAT m_fScheduleTimer;       // 0x0C
    TUINT m_uiConditions;               // 0x10
    TUINT m_uiFlags;               // 0x14
    EnemyList m_oEnemies;          // 0x18
    ABaseEntity *m_pSelectedEnemy; // 0x20
    TINT m_iAttackType;            // 0x24: -1 for none
    TFLOAT m_fAttackedTimer;       // 0x28: BeenAttackedTimedout once it runs out
    T2ObjectPool<Enemy, MAX_ENEMIES> m_oEnemyPool; // 0x30
};

inline ABaseEntity *AAIBehaviour::GetEntity() const
{
    return (ABaseEntity *)m_pOwner;
}

inline TBOOL AAIBehaviour::IsFlagged(TUINT a_uiFlag) const
{
    return (m_uiFlags & a_uiFlag) != 0;
}

inline TINT AAIBehaviour::GetCurrentAttackType() const
{
    return m_iAttackType;
}

inline void AAIBehaviour::SetCurrentAttackType(TINT a_iAttackType)
{
    m_iAttackType = a_iAttackType;
}

inline ABaseEntity *AAIBehaviour::GetSelectedEnemy() const
{
    return m_pSelectedEnemy;
}

#endif
