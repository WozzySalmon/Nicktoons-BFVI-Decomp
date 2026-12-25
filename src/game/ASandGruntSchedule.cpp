// Unit 0x7F0DA93C-0x7F0DAEA4: the sand grunt's schedules (ASandGruntSchedule).

#include <new>
#include "game/ASandGruntBehaviour.h"
#include "game/AAINavigator.h"
#include "game/APathfindingComponent.h"
#include "toshi/TScheduleTable.h"

TScheduleTable<1> g_oSandGruntSchedules;

ASandGruntSchedule::ASandGruntSchedule(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity)
{
}

ASandGruntSchedule::~ASandGruntSchedule() {}

const TScheduleTask ASandGruntSchedule::ms_aTeleport[] = { { TASK_Teleport, -1.0f } };

void ASandGruntSchedule::InitialiseStatic()
{
    g_oSandGruntSchedules.m_iBase = SANDGRUNTSCHEDULE_Teleport;
    g_oSandGruntSchedules.m_aEntries[SANDGRUNTSCHEDULE_Teleport - g_oSandGruntSchedules.m_iBase].Set(SANDGRUNTSCHEDULE_Teleport, ms_aTeleport, 1, 1,
                                                                                "SANDGRUNTSCHEDULE_Teleport");
}

TBOOL ASandGruntSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case TASK_Teleport:
        GetEnemy()->StartStatesForTask(TASK_Teleport);
        return TTRUE;
    case BASETASK_GotoAttack: {
        AEnemyBehaviour *pBehaviour = m_pEnemyBehaviour;
        if (!pBehaviour->GetSelectedEnemy())
            return TFALSE;
        TVector4 vPoint = pBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL);
        if (pBehaviour->WithinAttackRange(vPoint, -1)) {
            OnTaskFinished(BASETASK_GotoAttack, TFALSE);
            return TTRUE;
        }
        if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, TNULL, -1.0f, TTRUE, TTRUE, TTRUE, TTRUE, TVector4::VEC_ZERO) == 0) {
            m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                     TNULL, 0, 0);
            return TTRUE;
        }
        if (((ASandGrunt *)m_pOwner)->CanTeleport() &&
            m_pEnemyBehaviour->m_iSurroundResult == 2) {
            m_pNavigator->ClearGoal(TTRUE);
            CancelPathBuildJob();
            if (((ASandGrunt *)m_pOwner)->SetTeleport(vPoint))
                return StartTask(TASK_Teleport);
        }
        return TFALSE;
    }
    default:
        return AEnemySchedule::StartTask(a_eTask);
    }
}

void ASandGruntSchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case TASK_Teleport:
        if (GetEnemy()->HasFinishedTask(TASK_Teleport)) {
            AEnemyBehaviour *pBehaviour = m_pEnemyBehaviour;
            TVector4 vPoint = pBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL);
            if (pBehaviour->WithinAttackRange(vPoint, -1))
                OnTaskFinished(TASK_Teleport, TFALSE);
            else
                OnTaskFailed(TASK_Teleport);
        }
        break;
    case BASETASK_GotoAttack:
        if (TVector4::VEC_ZERO.IsEqual(((ASandGrunt *)m_pOwner)->m_vTeleport) != TTRUE)
            UpdateTask(TASK_Teleport, a_fDeltaTime);
        else
            AEnemySchedule::UpdateTask(BASETASK_GotoAttack, a_fDeltaTime);
        break;
    default:
        AEnemySchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

void ASandGruntSchedule::HandleFailedPathBuildJob(TINT a_eTask, const TVector4 &a_rcGoal)
{
    if (a_eTask == BASETASK_GotoAttack && ((ASandGrunt *)m_pOwner)->CanTeleport()) {
        if (((ASandGrunt *)m_pOwner)->SetTeleport(a_rcGoal))
            StartTask(TASK_Teleport);
        else
            OnTaskFailed(BASETASK_GotoAttack);
    } else {
        AEnemySchedule::HandleFailedPathBuildJob(a_eTask, a_rcGoal);
    }
}

void ASandGruntSchedule::OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance)
{
    if (a_eTask == ENEMYTASK_Appear)
        ((ASandGrunt *)m_pOwner)->m_bHidden = TFALSE;
    AEnemySchedule::OnTaskFinished(a_eTask, a_bNoAdvance);
}

TScheduleEntry *ASandGruntSchedule::TranslateSchedule(TINT a_eSchedule)
{
    TBOOL bInRange = TFALSE;
    if (a_eSchedule >= g_oSandGruntSchedules.m_iBase)
        bInRange = a_eSchedule < g_oSandGruntSchedules.m_iBase + 1;
    if (bInRange)
        return &g_oSandGruntSchedules.m_aEntries[a_eSchedule - g_oSandGruntSchedules.m_iBase];
    return AEnemySchedule::TranslateSchedule(a_eSchedule);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandGruntSchedule_Stripped()
{
    return -1.0f;
}
