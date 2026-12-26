// The ASandMonster: its schedules (ASandMonsterSchedule).
#include <new>
#include "game/ASandMonsterBehaviour.h"

TScheduleTable<2> g_oSandMonsterSchedules;

ASandMonsterSchedule::ASandMonsterSchedule(ABaseEntity *a_pEntity)
    : ASandGruntSchedule(a_pEntity)
{
}

ASandMonsterSchedule::~ASandMonsterSchedule() {}

const TScheduleTask ASandMonsterSchedule::ms_aStunned[] = { { TASK_Stunned, -1.0f } };
const TScheduleTask ASandMonsterSchedule::ms_aBlockMelee[] = { { TASK_BlockMelee, -1.0f } };

void ASandMonsterSchedule::InitialiseStatic()
{
    g_oSandMonsterSchedules.m_iBase = SANDMONSTERSCHEDULE_Stunned;
    g_oSandMonsterSchedules.m_aEntries[SANDMONSTERSCHEDULE_Stunned - g_oSandMonsterSchedules.m_iBase].Set(SANDMONSTERSCHEDULE_Stunned, ms_aStunned, 1, 6,
        "SANDMONSTERSCHEDULE_Stunned");
    g_oSandMonsterSchedules.m_aEntries[SANDMONSTERSCHEDULE_BlockMelee - g_oSandMonsterSchedules.m_iBase].Set(SANDMONSTERSCHEDULE_BlockMelee, ms_aBlockMelee, 1, 5,
        "SANDMONSTERSCHEDULE_BlockMelee");
}

TBOOL ASandMonsterSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case TASK_Stunned:
    case TASK_BlockMelee:
        GetEnemy()->StartStatesForTask(a_eTask);
        break;
    case BASETASK_FaceEnemy:
        OverrideTaskTime(GetData()->m_fFaceEnemyTime);
        return ASandGruntSchedule::StartTask(BASETASK_FaceEnemy);
    default:
        return ASandGruntSchedule::StartTask(a_eTask);
    }
    return TTRUE;
}

void ASandMonsterSchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case TASK_Stunned:
    case TASK_BlockMelee:
        if (GetEnemy()->HasFinishedTask(a_eTask))
            OnTaskFinished(a_eTask, TFALSE);
        break;
    default:
        ASandGruntSchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

TFLOAT ASandMonsterSchedule::GetAttackRecoverTime()
{
    switch (m_pEnemyBehaviour->GetCurrentAttackType()) {
    case ASandMonsterBehaviour::ATTACKTYPE_Jump:
        return GetData()->m_fAttackRecoverTime;
    default:
        return ASandGruntSchedule::GetAttackRecoverTime();
    }
}

TFLOAT ASandMonsterSchedule::GetGotoAttackTimeLimit() { return GetData()->m_fGotoAttackTimeLimit; }

TFLOAT ASandMonsterSchedule::GetGotoAttackTimeUpdate() { return GetData()->m_fGotoAttackTimeUpdate; }

TBOOL ASandMonsterSchedule::CanScheduleInterrupt(TINT a_eSchedule)
{
    if (a_eSchedule == ENEMYSCHEDULE_Fall && GetActiveSchedule() == BASESCHEDULE_Attack && m_pEnemyBehaviour->GetCurrentAttackType() == ASandMonsterBehaviour::ATTACKTYPE_Jump)
        return TFALSE;
    return AAISchedule::CanScheduleInterrupt(a_eSchedule);
}

TScheduleEntry *ASandMonsterSchedule::TranslateSchedule(TINT a_eSchedule)
{
    TBOOL bInRange = TFALSE;
    if (a_eSchedule >= g_oSandMonsterSchedules.m_iBase)
        bInRange = a_eSchedule < g_oSandMonsterSchedules.m_iBase + 2;
    if (bInRange)
        return &g_oSandMonsterSchedules.m_aEntries[a_eSchedule - g_oSandMonsterSchedules.m_iBase];
    return ASandGruntSchedule::TranslateSchedule(a_eSchedule);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandMonsterSchedule_Stripped()
{
    return -1.0f;
}
