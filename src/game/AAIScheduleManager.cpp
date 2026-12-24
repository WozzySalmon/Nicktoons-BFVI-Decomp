// Unit 0x7F161D58-0x7F161E30: AAIScheduleManager, as in OpenToshi.
#include <new>
#include "game/AAIScheduleManager.h"

AAIScheduleManager::AAIScheduleManager()
    : m_iTask(0), m_pList(TNULL), m_eSchedule(-1), m_fTaskTime(0.0f)
{
}

void AAIScheduleManager::Reset()
{
    m_iTask = 0;
    m_fTaskTime = 0.0f;
}

void AAIScheduleManager::Update(TFLOAT a_fDeltaTime)
{
    m_fTaskTime += a_fDeltaTime;
}

void AAIScheduleManager::AdvanceTask()
{
    if (!IsLastTask()) {
        m_iTask++;
        m_fTaskTime = 0.0f;
    }
}

void AAIScheduleManager::SetScheduleList(TScheduleEntry *a_pList, TINT a_eSchedule)
{
    m_pList = a_pList;
    m_eSchedule = a_eSchedule;
    Reset();
}

// Stand-ins for functions the linker removed (TSTRIPPED). Only their
// constants, 0.0f and 0.01f, are left.
static TSTRIPPED TFLOAT AAIScheduleManager_Stripped1()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT AAIScheduleManager_Stripped2()
{
    return 0.01f;
}
