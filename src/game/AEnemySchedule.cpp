// Unit 0x7F0D2C6C-0x7F0D4380: AEnemySchedule (OpenToshi's is a later version).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAINavigator.h"
#include "game/ABuildPathJob.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"
#include "game/APathfindingComponent.h"
#include "game/AStaticCVars.h"
#include "game/ACollisionObject.h"
#include "game/AEnemyManager.h"

extern TScheduleTable<AEnemySchedule::NUM_SCHEDULES> g_oEnemySchedules;

AEnemySchedule::AEnemySchedule(ABaseEntity *a_pEntity)
    : AAISchedule(a_pEntity)
{
    m_pEnemyBehaviour = TNULL;
    m_iNumPaths = 0;
    m_pEnemyBehaviour = (AEnemyBehaviour *)GetEnemy()->GetBehaviour();
}

AEnemySchedule::~AEnemySchedule() {}

// Each schedule's tasks: the task's number and its time (-1: no limit).
const TScheduleTask AEnemySchedule::ms_aSpawn[] = { { ENEMYTASK_Appear, -1.0f }, { BASETASK_Idle, 0.5f } };
const TScheduleTask AEnemySchedule::ms_aStationaryAttack[] = { { ENEMYTASK_CheckEnemy, 0.0f }, { BASETASK_FaceEnemy, 0.0f }, { BASETASK_Attack, -1.0f }, { BASETASK_AttackWait, -1.0f } };
const TScheduleTask AEnemySchedule::ms_aSurroundEnemy[] = { { BASETASK_ChooseAttack, 0.0f }, { BASETASK_GotoAttack, -1.0f }, { BASETASK_FaceEnemy, 0.0f }, { BASETASK_Idle, 1.0f } };
const TScheduleTask AEnemySchedule::ms_aTaunt[] = { { BASETASK_FaceEnemy, 0.0f }, { ENEMYTASK_Taunt, -1.0f }, { BASETASK_Idle, 0.5f } };
const TScheduleTask AEnemySchedule::ms_aStareAtEnemy[] = { { ENEMYTASK_StareAtEnemy, 2.0f } };
const TScheduleTask AEnemySchedule::ms_aGotoScout[] = { { ENEMYTASK_GotoScout, -1.0f } };
const TScheduleTask AEnemySchedule::ms_aHidden[] = { { ENEMYTASK_Hidden, 10.0f } };
const TScheduleTask AEnemySchedule::ms_aStunned[] = { { ENEMYTASK_Stunned, -1.0f } };
const TScheduleTask AEnemySchedule::ms_aFall[] = { { ENEMYTASK_Fall, -1.0f } };
const TScheduleTask AEnemySchedule::ms_aChargeWayPoints[] = { { ENEMYTASK_ChargeWayPoints, -1.0f } };

void AEnemySchedule::InitialiseStatic()
{
    g_oEnemySchedules.m_iBase = 25;
    g_oEnemySchedules.m_aEntries[25 - g_oEnemySchedules.m_iBase].Set(25, ms_aSpawn, 2, 3, "ENEMYSCHEDULE_Spawn");
    g_oEnemySchedules.m_aEntries[26 - g_oEnemySchedules.m_iBase].Set(26, ms_aStationaryAttack, 4, 2, "ENEMYSCHEDULE_StationaryAttack");
    g_oEnemySchedules.m_aEntries[27 - g_oEnemySchedules.m_iBase].Set(27, ms_aSurroundEnemy, 4, 1, "ENEMYSCHEDULE_SurroundEnemy");
    g_oEnemySchedules.m_aEntries[29 - g_oEnemySchedules.m_iBase].Set(29, ms_aTaunt, 3, 0, "ENEMYSCHEDULE_Taunt");
    g_oEnemySchedules.m_aEntries[28 - g_oEnemySchedules.m_iBase].Set(28, ms_aStareAtEnemy, 1, 0, "ENEMYSCHEDULE_StareAtEnemy");
    g_oEnemySchedules.m_aEntries[30 - g_oEnemySchedules.m_iBase].Set(30, ms_aGotoScout, 1, 1, "ENEMYSCHEDULE_GotoScout");
    g_oEnemySchedules.m_aEntries[31 - g_oEnemySchedules.m_iBase].Set(31, ms_aHidden, 1, 2, "ENEMYSCHEDULE_Hidden");
    g_oEnemySchedules.m_aEntries[32 - g_oEnemySchedules.m_iBase].Set(32, ms_aStunned, 1, 0, "ENEMYSCHEDULE_Stunned");
    g_oEnemySchedules.m_aEntries[33 - g_oEnemySchedules.m_iBase].Set(33, ms_aFall, 1, 3, "ENEMYSCHEDULE_Fall");
    g_oEnemySchedules.m_aEntries[34 - g_oEnemySchedules.m_iBase].Set(34, ms_aChargeWayPoints, 1, 1, "ENEMYSCHEDULE_ChargeWayPoints");
}

TBOOL AEnemySchedule::StartTask(TINT a_eTask)
{
    m_iNumPaths = 0;
    switch (a_eTask) {
    case ENEMYTASK_CheckEnemy:
        if (!m_pEnemyBehaviour->GetSelectedEnemy())
            return TFALSE;
        return m_pEnemyBehaviour->ChooseAttack(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), TTRUE, TFALSE) != -1;
    case BASETASK_Attack:
        m_pEnemyBehaviour->UpdateEnemyList(0.0f);
        if (!m_pEnemyBehaviour->GetSelectedEnemy())
            return TFALSE;
        if (m_pEnemyBehaviour->GetSelectEnemyType() == 1 &&
            !AEnemyManager::ms_pSingleton->StartAttack(GetEnemy(), m_pEnemyBehaviour->GetSelectedEnemy()))
            return TFALSE;
        GetEnemy()->StartStatesForTask(BASETASK_Attack);
        if (!GetEnemy()->m_bAttackFailed)
            break;
        GetEnemy()->m_bAttackFailed = TFALSE;
        OnTaskFailed(BASETASK_Attack);
        return TFALSE;
    case ENEMYTASK_StareAtEnemy:
        return m_pEnemyBehaviour->FaceSelectedEnemy(TFALSE);
    case ENEMYTASK_Appear:
    case ENEMYTASK_Taunt:
    case ENEMYTASK_Stunned:
    case ENEMYTASK_Hidden:
    case ENEMYTASK_Fall:
        GetEnemy()->StartStatesForTask(a_eTask);
        break;
    case ENEMYTASK_Unused:
        break;
    case BASETASK_Death:
        AAISchedule::StartTask(BASETASK_Death);
        break;
    case BASETASK_GotoLeader: {
        TVector4 vPoint;
        if (m_pEnemyBehaviour->IsNearLeader()) {
            OnTaskFinished(BASETASK_GotoLeader, TFALSE);
            return TTRUE;
        }
        if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, m_pEnemyBehaviour->m_pLeader, GetEnemy()->GetLeaderRange(), TTRUE, TTRUE, TFALSE,
                                                TTRUE, TVector4::VEC_ZERO) != 0)
            return TFALSE;
        m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                 TNULL, 0, 0);
        break;
    }
    case ENEMYTASK_GotoScout: {
        if (m_pEnemyBehaviour->IsInLeaderRange()) {
            OnTaskFinished(ENEMYTASK_GotoScout, TFALSE);
            return TTRUE;
        }
        TVector4 vPoint = GetEnemy()->GetPosition() - m_pEnemyBehaviour->m_pSquadMember->GetPosition();
        vPoint.NormaliseXZ();
        // Not used: the original takes the direction for the point.
        TFLOAT fDistance = 1.0f;
        TVector4 vGoal = m_pEnemyBehaviour->m_pSquadMember->GetPosition() + vPoint;
        if (!m_pEnemyBehaviour->EntityGroundPosition(&vPoint, fDistance, GetEntity()->GetCollisionObject(), 0))
            return TFALSE;
        m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                 TNULL, 0, 0);
        break;
    }
    case BASETASK_Flee: {
        if (m_pGroundGoalJob) {
            if (m_pGroundGoalJob->IsReady()) {
                TBOOL bSuccessful = m_pGroundGoalJob->IsSuccessful();
                CancelPathBuildJob();
                if (bSuccessful)
                    GetEnemy()->StartStatesForTask(BASETASK_Flee);
                else
                    OnTaskFailed(BASETASK_Flee);
            }
            break;
        }
        if (TVector4::DistanceSq(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), GetEntity()->GetPosition()) >=
            GetEnemy()->GetFleeRange() * GetEnemy()->GetFleeRange()) {
            OnTaskFinished(BASETASK_Flee, TFALSE);
            return TTRUE;
        }
        TVector4 vPoint;
        if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, TNULL, GetEnemy()->GetFleeRange(), TTRUE, TTRUE, TFALSE, TTRUE,
                                                TVector4::VEC_ZERO) != 0)
            return TFALSE;
        m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                 TNULL, 0, 0);
        break;
    }
    case ENEMYTASK_ChargeWayPoints: {
        TVector4 vPoint = GetEnemy()->GetPathPoint();
        if (vPoint == TVector4::VEC_ZERO)
            return TFALSE;
        m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                 TNULL, 0, 0);
        break;
    }
    case BASETASK_ChooseAttack:
        if (!m_pEnemyBehaviour->GetSelectedEnemy())
            return TFALSE;
        return m_pEnemyBehaviour->ChooseAttack(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), TTRUE, TTRUE) != -1;
    case BASETASK_GotoAttack: {
        if (!m_pEnemyBehaviour->GetSelectedEnemy())
            return TFALSE;
        if (m_pEnemyBehaviour->WithinAttackRange(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), -1)) {
            OnTaskFinished(BASETASK_GotoAttack, TFALSE);
            return TTRUE;
        }
        TVector4 vPoint;
        if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, TNULL, -1.0f, TTRUE, TTRUE, TFALSE, TTRUE, TVector4::VEC_ZERO) != 0)
            return TFALSE;
        m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                 TNULL, 0, 0);
        break;
    }
    default:
        return AAISchedule::StartTask(a_eTask);
    }
    return TTRUE;
}

void AEnemySchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case ENEMYTASK_CheckEnemy:
        OnTaskFinished(ENEMYTASK_CheckEnemy, TFALSE);
        break;
    case BASETASK_Attack:
        if (GetEnemy()->m_bAttackFailed) {
            GetEnemy()->m_bAttackFailed = TFALSE;
            OnTaskFailed(BASETASK_Attack);
            m_pEnemyBehaviour->m_iSurroundResult = -1;
        }
        // fall through
    case ENEMYTASK_Stunned:
        if (GetEnemy()->HasFinishedTask(a_eTask))
            OnTaskFinished(a_eTask, TFALSE);
        break;
    case ENEMYTASK_Taunt:
        m_pEnemyBehaviour->FaceSelectedEnemy(TFALSE);
        if (m_pEnemyBehaviour->ChooseAttack(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), TTRUE, TFALSE) != -1)
            OnTaskFinished(ENEMYTASK_Taunt, TTRUE);
        else if (GetEnemy()->HasFinishedTask(ENEMYTASK_Taunt))
            OnTaskFinished(ENEMYTASK_Taunt, TFALSE);
        break;
    case ENEMYTASK_Appear:
    case ENEMYTASK_Fall:
        if (GetEnemy()->HasFinishedTask(a_eTask))
            OnTaskFinished(a_eTask, TFALSE);
        break;
    case ENEMYTASK_Hidden:
        // Until an enemy is near.
        m_fRepathTimer -= a_fDeltaTime;
        if (m_fRepathTimer <= 0.0f) {
            m_fRepathTimer = GetGotoAttackTimeUpdate();
            TFLOAT fDistanceSq = m_pEnemyBehaviour->GetDistanceSqToClosestEnemy(TTRUE);
            TFLOAT fRange = GetEnemy()->GetVisualRange();
            fRange *= fRange;
            if (fDistanceSq >= 0.0f && fDistanceSq <= fRange) {
                OnTaskFinished(a_eTask, TFALSE);
                break;
            }
        }
        if (IsTaskTimedOut())
            OnTaskFinished(a_eTask, TFALSE);
        break;
    case BASETASK_GotoLeader: {
        TVector4 vPoint;
        if (HasPathBuildJob(BASETASK_GotoLeader))
            break;
        if (IsTaskTimedOut() || !m_pEnemyBehaviour->HasLeader() || m_pEnemyBehaviour->IsLeader()) {
            OnTaskFailed(a_eTask);
            break;
        }
        m_fRepathTimer -= a_fDeltaTime;
        if (m_fRepathTimer <= 0.0f) {
            m_fRepathTimer = GetGotoAttackTimeUpdate();
            if (m_pEnemyBehaviour->IsNearLeader()) {
                OnTaskFinished(BASETASK_GotoLeader, TFALSE);
            } else if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, m_pEnemyBehaviour->m_pLeader, GetEnemy()->GetLeaderRange(), TTRUE,
                                                           TTRUE, TFALSE, TTRUE, TVector4::VEC_ZERO) != 0) {
                OnTaskFailed(BASETASK_GotoLeader);
            } else {
                m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f,
                                                                                         TFALSE, TNULL, 0, 0);
            }
        } else {
            UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        }
        break;
    }
    case ENEMYTASK_GotoScout: {
        TVector4 vPoint;
        if (HasPathBuildJob(a_eTask))
            break;
        if (IsTaskTimedOut()) {
            OnTaskFailed(a_eTask);
            break;
        }
        m_fRepathTimer -= a_fDeltaTime;
        if (m_fRepathTimer <= 0.0f) {
            TINT iResult = m_pEnemyBehaviour->GetSurroundPoint(vPoint, m_pEnemyBehaviour->m_pSquadMember, GetEnemy()->GetLeaderRange(), TTRUE,
                                                               TTRUE, TFALSE, TTRUE, TVector4::VEC_ZERO);
            if (iResult == 0)
                m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f,
                                                                                         TFALSE, TNULL, 0, 0);
            else if (iResult == 1)
                UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
            else
                OnTaskFailed(a_eTask);
        } else {
            UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        }
        break;
    }
    case BASETASK_GotoAttack: {
        TVector4 vPoint;
        if (HasPathBuildJob(BASETASK_GotoAttack))
            break;
        if (IsTaskTimedOut()) {
            OnTaskFailed(BASETASK_GotoAttack);
            break;
        }
        m_fRepathTimer -= a_fDeltaTime;
        if (m_fRepathTimer <= 0.0f) {
            TINT iResult = m_pEnemyBehaviour->GetSurroundPoint(vPoint, TNULL, -1.0f, TTRUE, TTRUE, TFALSE, TTRUE, TVector4::VEC_ZERO);
            if (iResult == 0)
                m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f,
                                                                                         TFALSE, TNULL, 0, 0);
            else if (iResult == 1)
                UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
            else
                OnTaskFailed(a_eTask);
        } else {
            UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        }
        break;
    }
    case ENEMYTASK_ChargeWayPoints: {
        if (HasPathBuildJob(ENEMYTASK_ChargeWayPoints))
            break;
        if (m_pEnemyBehaviour->GetSelectedEnemy()) {
            OnTaskFinished(ENEMYTASK_ChargeWayPoints, TFALSE);
            break;
        }
        TVector4 vPoint = GetEnemy()->GetPathPoint();
        if (TVector4::VEC_ZERO == vPoint) {
            OnTaskFailed(ENEMYTASK_ChargeWayPoints);
        } else if (TVector4::DistanceSq(vPoint, GetEnemy()->GetPosition()) < 0.9f) {
            TBOOL bLast = GetEnemy()->IsAtLastPathPoint();
            GetEnemy()->NextPathPoint();
            if (!bLast) {
                vPoint = GetEnemy()->GetPathPoint();
                m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f,
                                                                                         TFALSE, TNULL, 0, 0);
            } else {
                OnTaskFinished(ENEMYTASK_ChargeWayPoints, TFALSE);
            }
        } else {
            UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        }
        break;
    }
    case ENEMYTASK_StareAtEnemy:
        m_pEnemyBehaviour->FaceSelectedEnemy(TFALSE);
        if (m_pEnemyBehaviour->ChooseAttack(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), TTRUE, TFALSE) != -1)
            OnTaskFinished(ENEMYTASK_StareAtEnemy, TTRUE);
        else if (IsTaskTimedOut())
            OnTaskFinished(ENEMYTASK_StareAtEnemy, TFALSE);
        break;
    case BASETASK_Idle:
        if (IsTaskTimedOut() || m_pEnemyBehaviour->GetSelectedEnemy())
            OnTaskFinished(BASETASK_Idle, TFALSE);
        break;
    case BASETASK_Fidget:
        if (GetEnemy()->HasFinishedTask(BASETASK_Fidget) || m_pEnemyBehaviour->GetSelectedEnemy())
            OnTaskFinished(BASETASK_Fidget, TFALSE);
        break;
    default:
        AAISchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

void AEnemySchedule::OnTaskFailed(TINT a_eTask)
{
    m_fTaskTimeOverride = -1.0f;
    switch (a_eTask) {
    case ENEMYTASK_ChargeWayPoints:
        m_pNavigator->ClearGoal(TTRUE);
        break;
    case BASETASK_GotoAttack:
        m_pEnemyBehaviour->UpdateFrustration(TFALSE);
        // fall through
    case BASETASK_Flee:
        m_pNavigator->ClearGoal(TTRUE);
        break;
    case BASETASK_Attack:
        if (m_pEnemyBehaviour->GetSelectEnemyType() == 1)
            AEnemyManager::ms_pSingleton->StopAttack(GetEnemy(), m_pEnemyBehaviour->GetSelectedEnemy());
        break;
    case BASETASK_Idle:
        break;
    }
    AAISchedule::OnTaskFailed(a_eTask);
}

void AEnemySchedule::OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance)
{
    m_fTaskTimeOverride = -1.0f;
    switch (a_eTask) {
    case ENEMYTASK_ChargeWayPoints:
        m_pNavigator->ClearGoal(TTRUE);
        break;
    case BASETASK_GotoAttack:
        m_pEnemyBehaviour->UpdateFrustration(TTRUE);
        // fall through
    case BASETASK_Flee:
        m_pNavigator->ClearGoal(TTRUE);
        break;
    case BASETASK_Attack:
        if (m_pEnemyBehaviour->GetSelectEnemyType() == 1)
            AEnemyManager::ms_pSingleton->StopAttack(GetEnemy(), m_pEnemyBehaviour->GetSelectedEnemy());
        break;
    case BASETASK_Death:
        GetEnemy()->ReleaseToWrapper();
        break;
    case BASETASK_Idle:
        break;
    }
    AAISchedule::OnTaskFinished(a_eTask, a_bNoAdvance);
}

TBOOL AEnemySchedule::HasPathBuildJob(TINT a_eTask)
{
    if (m_pGroundGoalJob) {
        if (m_pGroundGoalJob->IsReady()) {
            TBOOL bSuccessful = m_pGroundGoalJob->IsSuccessful();
            TVector4 vGoal = m_pGroundGoalJob->m_vGoal;
            CancelPathBuildJob();
            if (bSuccessful) {
                m_fRepathTimer = GetGotoAttackTimeUpdate();
                if (m_iNumPaths <= 0) {
                    m_fTaskTimeOverride = GetGotoAttackTimeLimit();
                    GetEnemy()->StartStatesForTask(a_eTask);
                }
                m_iNumPaths++;
            } else {
                HandleFailedPathBuildJob(a_eTask, vGoal);
            }
        }
        return TTRUE;
    }
    return TFALSE;
}

void AEnemySchedule::HandleFailedPathBuildJob(TINT a_eTask, const TVector4 &a_rcGoal) { OnTaskFailed(a_eTask); }

AEnemy *AEnemySchedule::GetEnemy() const { return (AEnemy *)m_pOwner; }

TFLOAT AEnemySchedule::GetAttackRecoverTime() { return AEnemyManager::ms_pSingleton->m_pData->m_fAttackRecoverTime; }
TFLOAT AEnemySchedule::GetGotoAttackTimeLimit() { return AEnemyManager::ms_pSingleton->m_pData->m_fGotoAttackTimeLimit; }
TFLOAT AEnemySchedule::GetGotoAttackTimeUpdate() { return AEnemyManager::ms_pSingleton->m_pData->m_fGotoAttackTimeUpdate; }

TBOOL AEnemySchedule::StartSchedule(TINT a_eSchedule)
{
    if (m_bScheduleActive && CanScheduleInterrupt(a_eSchedule))
        OnTaskFailed(m_pScheduleManager->GetCurrentTask());
    return AAISchedule::StartSchedule(a_eSchedule);
}

TScheduleEntry *AEnemySchedule::TranslateSchedule(TINT a_eSchedule)
{
    TBOOL bInRange = TFALSE;
    if (a_eSchedule >= g_oEnemySchedules.m_iBase)
        bInRange = a_eSchedule < g_oEnemySchedules.m_iBase + NUM_SCHEDULES;
    if (bInRange)
        return &g_oEnemySchedules.m_aEntries[a_eSchedule - g_oEnemySchedules.m_iBase];
    return AAISchedule::TranslateSchedule(a_eSchedule);
}

TScheduleTable<AEnemySchedule::NUM_SCHEDULES> g_oEnemySchedules;

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AEnemySchedule_Stripped()
{
    return -1.0f;
}

inline TUINT32 AEnemySchedule::IsEnabled() const { return !AStaticCVars::cvDisableEnemyAI.GetBool() && m_bEnabled; }
