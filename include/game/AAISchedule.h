#ifndef GAME_AAISCHEDULE_H
#define GAME_AAISCHEDULE_H

#include "game/TUnk7F0C4B38.h"
#include "toshi/T2Map.h"
#include "toshi/TScheduleEntry.h"

class AAIBehaviour;
class AAINavigator;
class ACharEntity;
class TVector4;

// AAIBaseSchedules' schedules (game/Unk7F15FFE8.cpp), by their own names.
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

// The tasks of the current schedule (OpenToshi's), 0x14 bytes.
class AAIScheduleManager {
public:
    TINT m_iTask;      // 0x00
    void *m_pList;     // 0x04
    TINT m_eSchedule;  // 0x08
    TFLOAT m_fTime;    // 0x0C
};

struct AAIScheduleComparator {
    static TINT Compare(TINT a_iA, TINT a_iB) { return a_iA - a_iB; }
};

template <class T, TINT MaxSize>
struct AAIScheduleInterruptList {
    TINT Size() const;

    TINT m_iNumElements;
    T m_aItems[MaxSize];
};

// The base of the AI schedules (OpenToshi's; abstract), 0x40 bytes: runs the
// tasks of the current schedule and asks the behaviour for the next schedule
// once it's finished. Code in game/Unk7F1603B0.cpp.
class AAISchedule : public TUnk7F0C4B38 {
public:
    // Schedules that may interrupt a schedule besides those of a higher
    // priority.
    struct CustomInterrupt {
        const TINT *m_pSchedules;
        TINT m_iNumSchedules;
    };

    typedef AAIScheduleInterruptList<CustomInterrupt, 10> CustomInterruptList;
    typedef T2Map<TINT, CustomInterruptList, AAIScheduleComparator> CustomInterruptMap;

    AAISchedule(ABaseEntity *a_pEntity);
    virtual ~AAISchedule();
    virtual void Unk7F0C4B8C(TFLOAT a_fDeltaTime); // OpenToshi's Tick
    virtual void Unk7F0C4B90();                    // OpenToshi's ResetComponent
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartSchedule(TINT a_eSchedule);
    virtual TBOOL CanScheduleInterrupt(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual void OnTaskFailed(TINT a_eTask);
    virtual void OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance);
    virtual void PostCreatePathBuildJob(const TVector4 &a_rvGoal) = 0;
    virtual void HandleFailedPathBuildJob(TINT a_eTask, const TVector4 &a_rvGoal) = 0;
    virtual void HandleSuccessfulPathBuildJob(TINT a_eTask, const TVector4 &a_rvGoal) = 0;

    ACharEntity *GetCharOwner() const;
    void OverrideTaskTime(TFLOAT a_fTime);
    TINT GetActiveSchedule() const;

    AAIScheduleManager *m_pScheduleManager; // 0x0C
    TBOOL m_bScheduleActive;                // 0x10
    AAIBehaviour *m_pBehaviour;             // 0x14: the owner's
    AAINavigator *m_pNavigator;             // 0x18: the owner's
    TFLOAT m_fTaskTimeOverride;             // 0x1C: -1.0f for none
    TFLOAT m_fGotoAttackTimer;              // 0x20
    CustomInterruptMap m_oCustomInterrupts; // 0x24
    void *m_pGroundGoalJob;                 // 0x3C
};

#endif
