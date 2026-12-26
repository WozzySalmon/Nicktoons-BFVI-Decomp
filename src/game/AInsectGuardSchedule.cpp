// An AInsectGuard: its schedules (AInsectGuardSchedule).
#include <new>
#include "game/AInsectGuardBehaviour.h"

TScheduleTable<1> g_oInsectGuardSchedules;

AInsectGuardSchedule::AInsectGuardSchedule(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity)
{
}

AInsectGuardSchedule::~AInsectGuardSchedule() {}

const TScheduleTask AInsectGuardSchedule::ms_aWarnEnemy[] = { { BASETASK_Stop, 0.0f }, { BASETASK_FaceEnemy, 0.0f }, { TASK_WarnEnemy, -1.0f } };

void AInsectGuardSchedule::InitialiseStatic()
{
    g_oInsectGuardSchedules.m_iBase = INSECTGUARDSCHEDULE_WarnEnemy;
    g_oInsectGuardSchedules.m_aEntries[INSECTGUARDSCHEDULE_WarnEnemy - g_oInsectGuardSchedules.m_iBase].Set(INSECTGUARDSCHEDULE_WarnEnemy, ms_aWarnEnemy, 3, 2,
                                                                                   "INSECTGUARDSCHEDULE_WarnEnemy");
}

TBOOL AInsectGuardSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case TASK_WarnEnemy:
        GetEnemy()->StartStatesForTask(TASK_WarnEnemy);
        return TTRUE;
    default:
        return AEnemySchedule::StartTask(a_eTask);
    }
}

void AInsectGuardSchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case TASK_WarnEnemy: {
        ABaseEntity *pTarget = m_pEnemyBehaviour->GetSelectedEnemy();
        if (pTarget) {
            m_pEnemyBehaviour->FaceSelectedEnemy(TFALSE);
            AEnemyBehaviour *pBehaviour = m_pEnemyBehaviour;
            if (!pBehaviour->WithinAttackRange(pBehaviour->GetEnemyPredictedPosition((ACharEntity *)pTarget, 0.5f, TNULL), 0))
                break;
        }
        OnTaskFinished(TASK_WarnEnemy, TFALSE);
        break;
    }
    default:
        AEnemySchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

TFLOAT AInsectGuardSchedule::GetAttackRecoverTime()
{
    switch (m_pEnemyBehaviour->GetCurrentAttackType()) {
    case AAIBehaviour::ATTACKTYPE_Melee:
        return GetData()->m_fAttackRecoverTime;
    default:
        return AEnemySchedule::GetAttackRecoverTime();
    }
}

TFLOAT AInsectGuardSchedule::GetGotoAttackTimeLimit() { return GetData()->m_fGotoAttackTimeLimit; }

TFLOAT AInsectGuardSchedule::GetGotoAttackTimeUpdate() { return GetData()->m_fGotoAttackTimeUpdate; }

TScheduleEntry *AInsectGuardSchedule::TranslateSchedule(TINT a_eSchedule)
{
    TBOOL bInRange = TFALSE;
    if (a_eSchedule >= g_oInsectGuardSchedules.m_iBase)
        bInRange = a_eSchedule < g_oInsectGuardSchedules.m_iBase + 1;
    if (bInRange)
        return &g_oInsectGuardSchedules.m_aEntries[a_eSchedule - g_oInsectGuardSchedules.m_iBase];
    return AEnemySchedule::TranslateSchedule(a_eSchedule);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AInsectGuardSchedule_Stripped()
{
    return -1.0f;
}
