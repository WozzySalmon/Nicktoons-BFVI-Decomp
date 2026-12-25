#ifndef GAME_AAISCHEDULE_H
#define GAME_AAISCHEDULE_H

#include "game/AAIScheduleManager.h"
#include "game/AEntityComponent.h"
#include "toshi/T2Map.h"
#include "toshi/T2Vector.h"
#include "toshi/TVector4.h"

class AAIBehaviour;
class AAINavigator;
class ABuildPathJob;
class ACharEntity;

// AAIBaseSchedules' schedules (game/AAIBaseSchedules.cpp), by their own names.
enum BASESCHEDULE {
    BASESCHEDULE_Idle = 1,
    BASESCHEDULE_Fidget,
    BASESCHEDULE_Patrol,
    BASESCHEDULE_Recoil,
    BASESCHEDULE_Attack,
    BASESCHEDULE_Block,
    BASESCHEDULE_GotoLeader,
    BASESCHEDULE_GotoGoal,
    BASESCHEDULE_Flee,
    BASESCHEDULE_Death
};

// The steps of the schedules. Players have more from 18 on (APlayerSchedule), enemies from
// 28 on (AEnemySchedule), and some enemies their own from 38 on. The names are ours.
enum BASETASK {
    BASETASK_FindPatrolGoal, // to a random place around it
    BASETASK_GotoLeader,
    BASETASK_Flee,
    BASETASK_MoveToGoal, // without a time limit
    BASETASK_GotoGoal,
    BASETASK_Stop,
    BASETASK_Recoil,
    BASETASK_RecoilWait, // stands still after it
    BASETASK_GotoAttack,
    BASETASK_FaceEnemy,
    BASETASK_ChooseAttack,
    BASETASK_Attack,
    BASETASK_AttackWait, // stands still after it
    BASETASK_Idle,
    BASETASK_WaitForGround,
    BASETASK_Fidget,
    BASETASK_Block,
    BASETASK_Death,
};

struct AAIScheduleComparator {
    static TINT Compare(TINT a_iA, TINT a_iB) { return a_iA - a_iB; }
};

// The base of the AI schedules (OpenToshi's; abstract), 0x40 bytes: runs the
// tasks of the current schedule and asks the behaviour for the next schedule
// once it's finished. Code in game/AAISchedule.cpp.
class AAISchedule : public AEntityComponent {
public:
    // Schedules that may interrupt a schedule besides those of a higher
    // priority.
    struct CustomInterrupt {
        const TINT *m_pSchedules;
        TINT m_iNumSchedules;
    };

    typedef T2Vector<CustomInterrupt, 10> CustomInterruptList;
    typedef T2Map<TINT, CustomInterruptList, AAIScheduleComparator> CustomInterruptMap;

    AAISchedule(ABaseEntity *a_pEntity);
    virtual ~AAISchedule();
    virtual void Tick(TFLOAT a_fDeltaTime); // OpenToshi's Tick
    virtual void ResetComponent();                    // OpenToshi's ResetComponent
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartSchedule(TINT a_eSchedule);
    virtual TBOOL CanScheduleInterrupt(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual void OnTaskFailed(TINT a_eTask);
    virtual void OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance);
    virtual TFLOAT GetAttackRecoverTime() = 0;
    virtual TFLOAT GetGotoAttackTimeLimit() = 0;
    virtual TFLOAT GetGotoAttackTimeUpdate() = 0;

    // Ends the current task and its schedule.
    void FinishCurrentTask();
    // When the navigator is done: -1 failed, 1 reached (2: the auxiliary path
    // goes on), 0 still moving; a_bFinishTask fails or finishes the current
    // task.
    TINT UpdateNavigatorGoal(TFLOAT a_fDeltaTime, TBOOL a_bFinishTask, TBOOL a_bAuxPath);
    // Somewhere around the owner, a_fMin to a_fMax away on X and on Z.
    TVector4 GetRandMoveLocation(TFLOAT a_fMax, TFLOAT a_fMin);
    void OverrideTaskTime(TFLOAT a_fTime);
    // Has the current task run out of time?
    TBOOL IsTaskTimedOut() const;
    TBOOL IsScheduleActive(TINT a_eSchedule) const;
    TINT GetActiveSchedule() const;
    ACharEntity *GetCharOwner() const;
    void CancelPathBuildJob();

    ABaseEntity *GetEntity() const TSTRIPPED;

    AAIScheduleManager *m_pScheduleManager; // 0x0C
    TBOOL m_bScheduleActive;                // 0x10
    AAIBehaviour *m_pBehaviour;             // 0x14: the owner's
    AAINavigator *m_pNavigator;             // 0x18: the owner's
    TFLOAT m_fTaskTimeOverride;             // 0x1C: -1.0f for none
    TFLOAT m_fGotoAttackTimer;              // 0x20
    CustomInterruptMap m_oCustomInterrupts; // 0x24
    ABuildPathJob *m_pGroundGoalJob;        // 0x3C
};

inline ABaseEntity *AAISchedule::GetEntity() const
{
    return (ABaseEntity *)m_pOwner;
}

// Defined here, not in AAIScheduleManager.h: their 0.0f would be in
// game/AAIScheduleManager.cpp's constants too.
inline TFLOAT AAIScheduleManager::GetTaskLimit() const
{
    return m_pList ? m_pList->m_pTasks[m_iTask].m_fTime : 0.0f;
}

inline void AAIScheduleManager::ResetTaskTime()
{
    m_fTaskTime = 0.0f;
}

#endif
