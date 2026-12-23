// Unit 0x7F0DA93C-0x7F0DAEA4: the sand grunt's schedules (ASandGruntSchedule).

#include <new>
#include "game/ASandGruntBehaviour.h"
#include "game/AAINavigator.h"
#include "game/APathfindingComponent.h"
#include "toshi/TScheduleTable.h"

TScheduleTable<1> lbl_800CD678;

ASandGruntSchedule::ASandGruntSchedule(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity)
{
}

ASandGruntSchedule::~ASandGruntSchedule() {}

const TScheduleTask ASandGruntSchedule::ms_aTeleport[] = { { TASK_Teleport, -1.0f } };

void ASandGruntSchedule::InitialiseStatic()
{
    lbl_800CD678.m_iBase = SANDGRUNTSCHEDULE_Teleport;
    lbl_800CD678.m_aEntries[SANDGRUNTSCHEDULE_Teleport - lbl_800CD678.m_iBase].Set(SANDGRUNTSCHEDULE_Teleport, ms_aTeleport, 1, 1,
                                                                                "SANDGRUNTSCHEDULE_Teleport");
}

TBOOL ASandGruntSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case TASK_Teleport:
        GetEnemy()->StartStatesForTask(TASK_Teleport);
        return TTRUE;
    case 8: {
        AEnemyBehaviour *pBehaviour = m_pEnemyBehaviour;
        if (!pBehaviour->GetSelectedEnemy())
            return TFALSE;
        TVector4 vPoint = pBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL);
        if (pBehaviour->WithinAttackRange(vPoint, -1)) {
            OnTaskFinished(8, TFALSE);
            return TTRUE;
        }
        if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, TNULL, -1.0f, TTRUE, TTRUE, TTRUE, TTRUE, TVector4::VEC_ZERO) == 0) {
            m_pGroundGoalJob = GetEntity()->Unk7F0C2928()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                     TNULL, 0, 0);
            return TTRUE;
        }
        if (((ASandGruntOwner *)m_pOwner)->Unk7F0DA534() &&
            m_pEnemyBehaviour->m_iSurroundResult == 2) {
            m_pNavigator->ClearGoal(TTRUE);
            CancelPathBuildJob();
            if (((ASandGruntOwner *)m_pOwner)->Unk7F0DA53C(vPoint))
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
    case 8:
        if (TVector4::VEC_ZERO.IsEqual(((ASandGruntOwner *)m_pOwner)->m_vTeleport) != TTRUE)
            UpdateTask(TASK_Teleport, a_fDeltaTime);
        else
            AEnemySchedule::UpdateTask(8, a_fDeltaTime);
        break;
    default:
        AEnemySchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

void ASandGruntSchedule::HandleFailedPathBuildJob(TINT a_eTask, const TVector4 &a_rcGoal)
{
    if (a_eTask == 8 && ((ASandGruntOwner *)m_pOwner)->Unk7F0DA534()) {
        if (((ASandGruntOwner *)m_pOwner)->Unk7F0DA53C(a_rcGoal))
            StartTask(TASK_Teleport);
        else
            OnTaskFailed(8);
    } else {
        AEnemySchedule::HandleFailedPathBuildJob(a_eTask, a_rcGoal);
    }
}

void ASandGruntSchedule::OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance)
{
    if (a_eTask == 28)
        ((ASandGruntOwner *)m_pOwner)->m_iUnk1F4 = 0;
    AEnemySchedule::OnTaskFinished(a_eTask, a_bNoAdvance);
}

TScheduleEntry *ASandGruntSchedule::TranslateSchedule(TINT a_eSchedule)
{
    TBOOL bInRange = TFALSE;
    if (a_eSchedule >= lbl_800CD678.m_iBase)
        bInRange = a_eSchedule < lbl_800CD678.m_iBase + 1;
    if (bInRange)
        return &lbl_800CD678.m_aEntries[a_eSchedule - lbl_800CD678.m_iBase];
    return AEnemySchedule::TranslateSchedule(a_eSchedule);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT TUnk7F0DA93C_Stripped()
{
    return -1.0f;
}
