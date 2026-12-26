// An AVegieBrute: its schedules (AVegieBruteSchedule).
#include <new>
#include "game/AVegieBruteBehaviour.h"

TScheduleTable<1> g_oVegieBruteSchedules;

AVegieBruteSchedule::AVegieBruteSchedule(ABaseEntity *a_pEntity)
    : AFuriousFloraSchedule(a_pEntity)
{
}

AVegieBruteSchedule::~AVegieBruteSchedule() {}

const TScheduleTask AVegieBruteSchedule::ms_aBlockCounter[] = { { BASETASK_Stop, 0.0f }, { BASETASK_Block, -1.0f }, { TASK_BlockCounter, -1.0f }, { BASETASK_AttackWait, -1.0f } };

void AVegieBruteSchedule::InitialiseStatic()
{
    g_oVegieBruteSchedules.m_iBase = VEGIEBRUTESCHEDULE_BlockCounter;
    g_oVegieBruteSchedules.m_aEntries[VEGIEBRUTESCHEDULE_BlockCounter - g_oVegieBruteSchedules.m_iBase].Set(VEGIEBRUTESCHEDULE_BlockCounter, ms_aBlockCounter, 4, 5,
        "VEGIEBRUTESCHEDULE_BlockCounter");
}

TBOOL AVegieBruteSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case TASK_BlockCounter:
        GetVegieBrute()->StartStatesForTask(TASK_BlockCounter);
        return TTRUE;
    default:
        return AEnemySchedule::StartTask(a_eTask);
    }
}

void AVegieBruteSchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case TASK_BlockCounter:
        if (((AEnemy *)GetVegieBrute())->HasFinishedTask(TASK_BlockCounter))
            OnTaskFinished(TASK_BlockCounter, TFALSE);
        break;
    default:
        AFuriousFloraSchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

ACharEntity *AVegieBruteSchedule::GetVegieBrute() const { return (ACharEntity *)m_pOwner; }

TFLOAT AVegieBruteSchedule::GetAttackRecoverTime()
{
    switch (m_pEnemyBehaviour->GetCurrentAttackType()) {
    case AVegieBruteBehaviour::ATTACKTYPE_Bite:
        return GetData()->m_fAttackRecoverTime0;
    case AVegieBruteBehaviour::ATTACKTYPE_Spit:
        return GetData()->m_fAttackRecoverTime1;
    case AVegieBruteBehaviour::ATTACKTYPE_Counter:
        return GetData()->m_fAttackRecoverTime2;
    default:
        return AFuriousFloraSchedule::GetAttackRecoverTime();
    }
}

TScheduleEntry *AVegieBruteSchedule::TranslateSchedule(TINT a_eSchedule)
{
    TBOOL bInRange = TFALSE;
    if (a_eSchedule >= g_oVegieBruteSchedules.m_iBase)
        bInRange = a_eSchedule < g_oVegieBruteSchedules.m_iBase + 1;
    if (bInRange)
        return &g_oVegieBruteSchedules.m_aEntries[a_eSchedule - g_oVegieBruteSchedules.m_iBase];
    return AFuriousFloraSchedule::TranslateSchedule(a_eSchedule);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AVegieBruteSchedule_Stripped()
{
    return -1.0f;
}
