#ifndef TOSHI_TSCHEDULEENTRY_H
#define TOSHI_TSCHEDULEENTRY_H

#include "toshi/Defines.h"

struct TScheduleTask;

struct TScheduleEntry {
    const TScheduleTask *m_pTasks;
    TINT m_iNumTasks;
    TINT m_iPriority;
    const TCHAR *m_pName;

    void Set(TINT a_iId, const TScheduleTask *a_pTasks, TINT a_iNumTasks, TINT a_iPriority, const TCHAR *a_pName);
};

#endif
