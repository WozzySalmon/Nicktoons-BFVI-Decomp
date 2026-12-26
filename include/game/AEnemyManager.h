#ifndef GAME_AENEMYMANAGER_H
#define GAME_AENEMYMANAGER_H

#include "game/AEnemy.h"
#include "toshi/TStaticSingleton.h"
#include "toshi/T2Array.h"
#include "toshi/T2DList.h"
#include "toshi/T2SortedList.h"
#include "toshi/TVector4.h"

class TTRB;
struct AWaypointDataPath;

// An enemy in one of the manager's lists (0x10 bytes).
class AEnemyListNode : public T2DList<AEnemyListNode>::Node {
public:
    AEnemyListNode() : m_pEnemy(TNULL) {}
    virtual ~AEnemyListNode() {}

    AEnemy *m_pEnemy; // 0x8
};

// An enemy that has chosen a target (0x40 bytes).
class AEnemyAttackerNode : public T2DList<AEnemyAttackerNode>::Node {
public:
    AEnemyAttackerNode() : m_pEnemy(TNULL), m_fTime(0.0f), m_vHalfSize(TVector4::VEC_ZERO), m_vPoint(TVector4::VEC_ZERO) {}
    virtual ~AEnemyAttackerNode() {}

    AEnemy *m_pEnemy;     // 0x8
    TFLOAT m_fTime;       // 0xC: how long it may still attack
    TVector4 m_vHalfSize; // 0x10
    TVector4 m_vPoint;    // 0x20: where it goes, from the target (VEC_ZERO: nowhere)
};

// A target of the enemies (0x14 bytes).
class AEnemyTarget {
public:
    AEnemyTarget() : m_pTarget(TNULL), m_pAttacker(TNULL) {}
    virtual ~AEnemyTarget() {}

    ABaseEntity *m_pTarget;              // 0x0: TNULL when it isn't used
    AEnemyAttackerNode *m_pAttacker;     // 0x4: the one that may attack it now
    T2DList<AEnemyAttackerNode> m_oList; // 0x8: all that have it as their target
};

// An enemy in one of the update lists (0x14 bytes): the near ones first, then
// the ones that have waited longest.
class AEnemyUpdateNode : public T2DList<AEnemyUpdateNode>::Node {
public:
    struct EnemySortResults {
        TINT operator()(const AEnemyUpdateNode &a_rcVal1, const AEnemyUpdateNode &a_rcVal2) const
        {
            TUINT uiLOD1 = a_rcVal1.m_pEnemy->GetFlags() & AEntityFlags::LOD_Mask;
            TUINT uiLOD2 = a_rcVal2.m_pEnemy->GetFlags() & AEntityFlags::LOD_Mask;
            if (uiLOD1 > uiLOD2)
                return -1;
            if (uiLOD1 < uiLOD2)
                return 1;
            if (a_rcVal1.m_fTime > a_rcVal2.m_fTime)
                return -1;
            return 1;
        }
    };

    AEnemyUpdateNode() {}
    virtual ~AEnemyUpdateNode() {}

    AEnemy *m_pEnemy; // 0x8
    TFLOAT m_fTime;   // 0xC: since its last update
};

// The enemies' manager (OpenToshi's AEnemyManager, 0x358 bytes): it makes the
// enemies the level needs, gives them out and takes them back, spreads their
// costly updates over the frames and knows who attacks whom. Code in
// game/AEnemyManager.cpp.
class AEnemyManager : public TStaticSingleton<AEnemyManager> {
public:
    enum {
        NUM_ENEMY_TYPES = 24,
        NUM_TARGETS = 20
    };

    // The values all enemies share ("Main" in data/entities/Enemies/data.trb).
    struct EnemiesData {
        const TCHAR *m_szName; // 0x0: "Enemies"; not read
        TFLOAT m_fMaxAttackTime;     // 0x4: how long an enemy may keep the target for itself
        TINT m_iEnvironmentFrames;   // 0x8: frames between two UpdateEnvironment
        TINT m_iEnemyListFrames;     // 0xC: frames between two UpdateEnemyList
        TINT m_iUnused10;            // 0x10: 35
        TINT m_iMaxBehaviourTasks;   // 0x14: the size of AEnemyBehaviour's pool
        TFLOAT m_fFleeRange;         // 0x18
        TFLOAT m_fWidthScale;        // 0x1C
        TFLOAT m_afThreatFactors[6]; // 0x20
        TFLOAT m_fFrustrationStep;   // 0x38
        TFLOAT m_fFrustrationMax;    // 0x3C
        TFLOAT m_fUnused40;          // 0x40: 0.5
        TINT m_iUnused44;            // 0x44: 5
        TFLOAT m_fAttackRecoverTime;    // 0x48
        TFLOAT m_fGotoAttackTimeLimit;  // 0x4C
        TFLOAT m_fGotoAttackTimeUpdate; // 0x50
        TFLOAT m_fFidgetFreq;           // 0x54
        TFLOAT m_fMaxInactiveTime;      // 0x58
    };

    typedef T2DList<AEnemyListNode> EnemyList;
    typedef T2SortedList<AEnemyUpdateNode, T2DList<AEnemyUpdateNode>, AEnemyUpdateNode::EnemySortResults> UpdateList;

    AEnemyManager();
    virtual ~AEnemyManager();
    virtual void DestroyPools();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void InitialiseSchedules();
    void InitialiseBehaviours();
    void DeinitialiseSchedules();
    void DeinitialiseBehaviours();
    void LoadTRB();
    void UnloadTRB();

    // Makes a_iCount enemies of a type.
    void InitEnemyPool(TINT a_iType, TINT a_iCount);
    // An active enemy that waits to be taken back, given out again.
    AEnemy *FindTimedOutEnemy(TINT a_iType);
    // Gives out an enemy; a_iSource: the ID of what it comes out of, or -1.
    AEnemy *CreateEnemy(TINT a_iType, const TVector4 &a_rcPosition, const TVector4 &a_rcFacing, TINT a_iPickupType, TINT a_iNumPickups,
                        TBOOL a_bHidden, TINT a_iSource, AWaypointDataPath *a_pPath, TINT a_iPathPoint);
    void ReleaseEnemy(AEnemy *a_pEnemy);
    void ReleaseActiveEnemies(TINT a_iType);
    // a_pEnemy forgets its leader and its target.
    void ResetEnemy(AEnemy *a_pEnemy);
    // The followers of a_pEnemy choose another leader.
    void ReplaceLeader(AEnemy *a_pEnemy);

    void InitEnemyUpdatePool(TINT a_iNumEnemies);
    void RemoveFromUpdateList(UpdateList &a_rList, AEnemy *a_pEnemy);
    void UpdateEnvironments(TFLOAT a_fDeltaTime);
    void UpdateEnemyList(TFLOAT a_fDeltaTime);
    void PushEnvironmentNode(AEnemyUpdateNode *a_pNode);
    void PushEnemyListNode(AEnemyUpdateNode *a_pNode);
    void ResortUpdateLists();
    void OnLODChanging(AEnemy *a_pEnemy, TINT a_iLOD);
    // They did something for debugging.
    void Unk7F0D62A0();
    void Unk7F0D62A4(TINT a_iList);
    void Unk7F0D62A8(TBOOL a_bEnvironment, TINT a_iUnused, AEnemyUpdateNode *a_pNode);

    // a_pEnemy's target changes from a_pOld to a_pNew (TNULL: none).
    void SetTarget(AEnemy *a_pEnemy, ABaseEntity *a_pOld, ABaseEntity *a_pNew);
    void RemoveAttacker(AEnemy *a_pEnemy, ABaseEntity *a_pTarget);
    void CheckTargets();
    void OnTargetChanged(AEnemy *a_pEnemy, ABaseEntity *a_pTarget, TBOOL a_bUnused);
    // How many enemies of a type (-1: all) have this target.
    TINT GetNumAttackers(ABaseEntity *a_pTarget, TINT a_iType);
    void OnLeaderChanged(AEnemy *a_pEnemy, ABaseEntity *a_pLeader);
    void InitAttackerPool(TINT a_iNumEnemies);
    TINT AddTarget(ABaseEntity *a_pTarget);
    void RemoveTarget(ABaseEntity *a_pTarget);
    TBOOL HasTarget(ABaseEntity *a_pTarget);
    TINT FindTarget(ABaseEntity *a_pTarget);
    // Takes the target for an attack (only one enemy at a time has it), and
    // gives it back.
    TBOOL StartAttack(AEnemy *a_pEnemy, ABaseEntity *a_pTarget);
    void StopAttack(AEnemy *a_pEnemy, ABaseEntity *a_pTarget);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
    TBOOL IsAttackedByOther(AEnemy *a_pEnemy, ABaseEntity *a_pTarget, TINT a_iTarget);
    // Takes the point beside a_pTarget if no other enemy has it.
    TBOOL TakePoint(AEnemy *a_pEnemy, ABaseEntity *a_pTarget, const TVector4 &a_rcPoint);
    void ReleasePoint(AEnemy *a_pEnemy, ABaseEntity *a_pTarget);
    AEnemyAttackerNode *FindAttacker(AEnemy *a_pEnemy, TINT a_iTarget);

    EnemyList *GetActiveList(TINT a_iType);
    TINT GetNumActive(TINT a_iType);
    TINT GetNumFree(TINT a_iType);
    TINT GetNumEnemies(TINT a_iType);
    AEnemyListNode *FindEnemyNode(AEnemy *a_pEnemy);
    void PauseForCutscene(TBOOL a_bPause);

    static AEnemyManager *ms_pSingleton;

    EnemyList m_aFreeLists[NUM_ENEMY_TYPES];   // 0x4
    EnemyList m_aActiveLists[NUM_ENEMY_TYPES]; // 0xC4
    T2DList<AEnemyAttackerNode> m_oFreeAttackers; // 0x184
    T2Array<AEnemyTarget, NUM_TARGETS> m_aTargets; // 0x18C
    TINT m_iResortTimer;                       // 0x31C: frames until the update lists are sorted again
    TBOOL m_bCanUpdate;                        // 0x320: one costly update a frame
    AEnemy *m_pEnvironmentEnemy;               // 0x324: the one whose environment was updated last
    TINT m_iEnvironmentTimer;                  // 0x328
    TINT m_iEnemyListTimer;                    // 0x32C
    TBOOL m_bPaused;                           // 0x330
    UpdateList m_oEnvironmentList;             // 0x334
    UpdateList m_oEnemyListList;               // 0x33C
    T2DList<AEnemyUpdateNode> m_oFreeUpdateNodes; // 0x344
    TTRB *m_pTRB;                              // 0x34C
    EnemiesData *m_pData;                      // 0x350
};

#endif
