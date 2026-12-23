// An ACrustyArmoured: its schedules (ACrustyArmouredSchedule).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACrustyArmouredBehaviour.h"
#include "game/AAINavigator.h"
#include "game/ABuildPathJob.h"
#include "game/APathfindingComponent.h"
#include "game/TUnk7F0BE9A4.h"

TScheduleTable<1> lbl_800CD8D8;

ACrustyArmouredSchedule::ACrustyArmouredSchedule(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity)
{
}

ACrustyArmouredSchedule::~ACrustyArmouredSchedule() {}

const TScheduleTask ACrustyArmouredSchedule::ms_aFindShell[] = { { TASK_PickUpShell, -1.0f } };

void ACrustyArmouredSchedule::InitialiseStatic()
{
    lbl_800CD8D8.m_iBase = CRUSTYARMOUREDSCHEDULE_FindShell;
    lbl_800CD8D8.m_aEntries[CRUSTYARMOUREDSCHEDULE_FindShell - lbl_800CD8D8.m_iBase].Set(CRUSTYARMOUREDSCHEDULE_FindShell, ms_aFindShell, 1, 2,
        "CRUSTYARMOUREDSCHEDULE_FindShell");
}

TBOOL ACrustyArmouredSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case TASK_GotoShell: {
        ACrustyArmouredOwner *pEnemy = (ACrustyArmouredOwner *)GetEnemy();
        TVector4 vTarget = pEnemy->m_pShell->GetPosition();
        TVector4 vDirection = vTarget - pEnemy->GetPosition();
        TFLOAT fDistance = vDirection.Magnitude();
        vDirection.NormaliseXZ();
        if (fDistance > GetData()->m_fShellDistance) {
            vTarget -= vDirection * GetData()->m_fShellDistance;
            m_pGroundGoalJob = GetEntity()->Unk7F0C2928()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vTarget, 0.01f, TFALSE,
                                                                                     TNULL, 0, 0);
        }
        break;
    }
    case TASK_PickUpShell: {
        ACrustyArmouredOwner *pOwner = (ACrustyArmouredOwner *)m_pOwner;
        ACrustyShellTarget *pShell = pOwner->m_pShell;
        if (pShell->IsState6Or7() || pShell->IsState8Or9()) {
            pOwner->Unk7F0E5384();
            return TFALSE;
        }
        GetEnemy()->StartStatesForTask(a_eTask);
        break;
    }
    case 8:
        if (m_pEnemyBehaviour->GetCurrentAttackType() == 2) {
            OnTaskFinished(8, TFALSE);
            return TTRUE;
        }
        return AEnemySchedule::StartTask(8);
    case 9:
        if (m_pEnemyBehaviour->GetCurrentAttackType() == 2) {
            OnTaskFinished(9, TFALSE);
            return TTRUE;
        }
        OverrideTaskTime(GetData()->m_fUnk3C);
        return AEnemySchedule::StartTask(9);
    default:
        return AEnemySchedule::StartTask(a_eTask);
    }
    return TTRUE;
}

void ACrustyArmouredSchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case TASK_GotoShell:
        if (m_pGroundGoalJob) {
            if (m_pGroundGoalJob->IsReady()) {
                TBOOL bSuccessful = m_pGroundGoalJob->IsSuccessful();
                CancelPathBuildJob();
                ACrustyArmouredOwner *pEnemy = (ACrustyArmouredOwner *)GetEnemy();
                if (bSuccessful) {
                    pEnemy->StartStatesForTask(a_eTask);
                } else {
                    pEnemy->Unk7F0E53D0();
                    OnTaskFailed(a_eTask);
                }
            }
        } else {
            ACrustyArmouredOwner *pOwner = (ACrustyArmouredOwner *)m_pOwner;
            ACrustyShellTarget *pShell = pOwner->m_pShell;
            if (pShell->IsState6Or7() || pShell->IsState8Or9()) {
                pOwner->Unk7F0E5384();
                OnTaskFailed(a_eTask);
            } else {
                UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
                TVector4 vDirection = pShell->GetPosition() - pOwner->GetPosition();
                vDirection.NormaliseXZ();
                pOwner->GetMotor()->m_vFacing = vDirection;
            }
        }
        break;
    case TASK_PickUpShell: {
        ACrustyArmouredOwner *pOwner = (ACrustyArmouredOwner *)m_pOwner;
        ACrustyShellTarget *pShell = pOwner->m_pShell;
        if (pShell && (pShell->IsState6Or7() || pShell->IsState8Or9())) {
            pOwner->Unk7F0E5384();
            OnTaskFailed(a_eTask);
        } else if (GetEnemy()->HasFinishedTask(a_eTask)) {
            OnTaskFinished(a_eTask, TFALSE);
        }
        break;
    }
    case 35:
        if (((ACrustyArmouredOwner *)m_pOwner)->m_iUnk1F4 == 0)
            OnTaskFinished(35, TFALSE);
        break;
    default:
        AEnemySchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

TFLOAT ACrustyArmouredSchedule::GetAttackRecoverTime()
{
    switch (m_pEnemyBehaviour->GetCurrentAttackType()) {
    case 1:
        return GetData()->m_fAttackRecoverTime1;
    case 0:
        return GetData()->m_fAttackRecoverTime0;
    case 2:
        return GetData()->m_fAttackRecoverTime2;
    default:
        return AEnemySchedule::GetAttackRecoverTime();
    }
}

TFLOAT ACrustyArmouredSchedule::GetGotoAttackTimeLimit() { return GetData()->m_fGotoAttackTimeLimit; }

TFLOAT ACrustyArmouredSchedule::GetGotoAttackTimeUpdate() { return GetData()->m_fGotoAttackTimeUpdate; }

TScheduleEntry *ACrustyArmouredSchedule::TranslateSchedule(TINT a_eSchedule)
{
    TBOOL bInRange = TFALSE;
    if (a_eSchedule >= lbl_800CD8D8.m_iBase)
        bInRange = a_eSchedule < lbl_800CD8D8.m_iBase + 1;
    if (bInRange)
        return &lbl_800CD8D8.m_aEntries[a_eSchedule - lbl_800CD8D8.m_iBase];
    return AEnemySchedule::TranslateSchedule(a_eSchedule);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ACrustyArmouredSchedule_Stripped()
{
    return -1.0f;
}
