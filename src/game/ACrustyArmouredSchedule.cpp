// An ACrustyArmoured: its schedules (ACrustyArmouredSchedule).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACrustyArmouredBehaviour.h"
#include "game/AAINavigator.h"
#include "game/ABuildPathJob.h"
#include "game/APathfindingComponent.h"
#include "game/AGndMotorComponent.h"

TScheduleTable<1> g_oCrustyArmouredSchedules;

ACrustyArmouredSchedule::ACrustyArmouredSchedule(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity)
{
}

ACrustyArmouredSchedule::~ACrustyArmouredSchedule() {}

const TScheduleTask ACrustyArmouredSchedule::ms_aFindShell[] = { { TASK_PickUpShell, -1.0f } };

void ACrustyArmouredSchedule::InitialiseStatic()
{
    g_oCrustyArmouredSchedules.m_iBase = CRUSTYARMOUREDSCHEDULE_FindShell;
    g_oCrustyArmouredSchedules.m_aEntries[CRUSTYARMOUREDSCHEDULE_FindShell - g_oCrustyArmouredSchedules.m_iBase].Set(CRUSTYARMOUREDSCHEDULE_FindShell, ms_aFindShell, 1, 2,
        "CRUSTYARMOUREDSCHEDULE_FindShell");
}

TBOOL ACrustyArmouredSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case TASK_GotoShell: {
        ACrustyArmoured *pEnemy = (ACrustyArmoured *)GetEnemy();
        TVector4 vTarget = pEnemy->m_pTargetShell->GetPosition();
        TVector4 vDirection = vTarget - pEnemy->GetPosition();
        TFLOAT fDistance = vDirection.Magnitude();
        vDirection.NormaliseXZ();
        if (fDistance > GetData()->m_fShellDistance) {
            vTarget -= vDirection * GetData()->m_fShellDistance;
            m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vTarget, 0.01f, TFALSE,
                                                                                     TNULL, 0, 0);
        }
        break;
    }
    case TASK_PickUpShell: {
        ACrustyArmoured *pOwner = (ACrustyArmoured *)m_pOwner;
        APropCrustyShell *pShell = pOwner->m_pTargetShell;
        if (pShell->IsHit() || pShell->IsExploding()) {
            pOwner->ForgetShell();
            return TFALSE;
        }
        GetEnemy()->StartStatesForTask(a_eTask);
        break;
    }
    case BASETASK_GotoAttack:
        if (m_pEnemyBehaviour->GetCurrentAttackType() == ACrustyArmouredBehaviour::ATTACKTYPE_Charge) {
            OnTaskFinished(BASETASK_GotoAttack, TFALSE);
            return TTRUE;
        }
        return AEnemySchedule::StartTask(BASETASK_GotoAttack);
    case BASETASK_FaceEnemy:
        if (m_pEnemyBehaviour->GetCurrentAttackType() == ACrustyArmouredBehaviour::ATTACKTYPE_Charge) {
            OnTaskFinished(BASETASK_FaceEnemy, TFALSE);
            return TTRUE;
        }
        OverrideTaskTime(GetData()->m_fFaceEnemyTime);
        return AEnemySchedule::StartTask(BASETASK_FaceEnemy);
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
                ACrustyArmoured *pEnemy = (ACrustyArmoured *)GetEnemy();
                if (bSuccessful) {
                    pEnemy->StartStatesForTask(a_eTask);
                } else {
                    pEnemy->FindOtherShell();
                    OnTaskFailed(a_eTask);
                }
            }
        } else {
            ACrustyArmoured *pOwner = (ACrustyArmoured *)m_pOwner;
            APropCrustyShell *pShell = pOwner->m_pTargetShell;
            if (pShell->IsHit() || pShell->IsExploding()) {
                pOwner->ForgetShell();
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
        ACrustyArmoured *pOwner = (ACrustyArmoured *)m_pOwner;
        APropCrustyShell *pShell = pOwner->m_pTargetShell;
        if (pShell && (pShell->IsHit() || pShell->IsExploding())) {
            pOwner->ForgetShell();
            OnTaskFailed(a_eTask);
        } else if (GetEnemy()->HasFinishedTask(a_eTask)) {
            OnTaskFinished(a_eTask, TFALSE);
        }
        break;
    }
    case ENEMYTASK_Hidden:
        if (((ACrustyArmoured *)m_pOwner)->m_bHiding == 0)
            OnTaskFinished(ENEMYTASK_Hidden, TFALSE);
        break;
    default:
        AEnemySchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

TFLOAT ACrustyArmouredSchedule::GetAttackRecoverTime()
{
    switch (m_pEnemyBehaviour->GetCurrentAttackType()) {
    case ACrustyArmouredBehaviour::ATTACKTYPE_Throw:
        return GetData()->m_fAttackRecoverTime1;
    case ACrustyArmouredBehaviour::ATTACKTYPE_Jump:
        return GetData()->m_fAttackRecoverTime0;
    case ACrustyArmouredBehaviour::ATTACKTYPE_Charge:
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
    if (a_eSchedule >= g_oCrustyArmouredSchedules.m_iBase)
        bInRange = a_eSchedule < g_oCrustyArmouredSchedules.m_iBase + 1;
    if (bInRange)
        return &g_oCrustyArmouredSchedules.m_aEntries[a_eSchedule - g_oCrustyArmouredSchedules.m_iBase];
    return AEnemySchedule::TranslateSchedule(a_eSchedule);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ACrustyArmouredSchedule_Stripped()
{
    return -1.0f;
}
