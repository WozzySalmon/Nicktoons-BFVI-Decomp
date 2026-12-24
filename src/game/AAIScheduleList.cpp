// Unit 0x7F161D44-0x7F161D58: a schedule's entry (OpenToshi's
// AAIScheduleList.cpp).
#include <new>
#include "toshi/TScheduleEntry.h"

void TScheduleEntry::Set(TINT a_iId, const TScheduleTask *a_pTasks, TINT a_iNumTasks, TINT a_iPriority, const TCHAR *a_pName)
{
    m_iNumTasks = a_iNumTasks;
    m_pTasks = a_pTasks;
    m_pName = a_pName;
    m_iPriority = a_iPriority;
}
