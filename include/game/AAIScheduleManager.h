#ifndef GAME_AAISCHEDULEMANAGER_H
#define GAME_AAISCHEDULEMANAGER_H

#include "toshi/TScheduleEntry.h"
#include "toshi/TScheduleTask.h"

// The progress of an AAISchedule through the tasks of its schedule
// (OpenToshi's), 0x14 bytes. Code in game/AAIScheduleManager.cpp.
class AAIScheduleManager {
public:
    AAIScheduleManager();
    virtual void Update(TFLOAT a_fDeltaTime);

    void Reset();
    void AdvanceTask();
    void SetScheduleList(TScheduleEntry *a_pList, TINT a_eSchedule);

    // The current task and schedule, -1 without a schedule.
    TINT GetCurrentTask() const TSTRIPPED;
    TINT GetSchedule() const TSTRIPPED;
    TFLOAT GetTaskLimit() const TSTRIPPED;
    TBOOL IsLastTask() const TSTRIPPED;
    TScheduleEntry *GetScheduleList() const TSTRIPPED;
    TFLOAT GetTaskTime() const TSTRIPPED;
    void ResetTaskTime() TSTRIPPED;

    TINT m_iTask;            // 0x00: index in m_pList
    TScheduleEntry *m_pList; // 0x04
    TINT m_eSchedule;        // 0x08
    TFLOAT m_fTaskTime;      // 0x0C
    // 0x10: vtable
};

inline TINT AAIScheduleManager::GetCurrentTask() const
{
    return m_pList ? m_pList->m_pTasks[m_iTask].m_iTask : -1;
}

inline TINT AAIScheduleManager::GetSchedule() const
{
    return m_pList ? m_eSchedule : -1;
}

inline TBOOL AAIScheduleManager::IsLastTask() const
{
    return m_pList ? m_iTask == m_pList->m_iNumTasks - 1 : TFALSE;
}

inline TScheduleEntry *AAIScheduleManager::GetScheduleList() const
{
    return m_pList;
}

inline TFLOAT AAIScheduleManager::GetTaskTime() const
{
    return m_fTaskTime;
}

#endif
