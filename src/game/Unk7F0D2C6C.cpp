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

extern TScheduleTable<AEnemySchedule::NUM_SCHEDULES> s_aSchedules __asm__("lbl_800CD530");

AEnemySchedule::AEnemySchedule(ABaseEntity *a_pEntity)
    : AAISchedule(a_pEntity)
{
    m_pEnemyBehaviour = TNULL;
    m_iNumPaths = 0;
    m_pEnemyBehaviour = (AEnemyBehaviour *)GetEnemy()->GetBehaviour();
}

AEnemySchedule::~AEnemySchedule() {}

// Each schedule's tasks: the task's number and its time (-1: no limit).
const TScheduleTask AEnemySchedule::ms_aSpawn[] = { { 28, -1.0f }, { 13, 0.5f } };
const TScheduleTask AEnemySchedule::ms_aStationaryAttack[] = { { 29, 0.0f }, { 9, 0.0f }, { 11, -1.0f }, { 12, -1.0f } };
const TScheduleTask AEnemySchedule::ms_aSurroundEnemy[] = { { 10, 0.0f }, { 8, -1.0f }, { 9, 0.0f }, { 13, 1.0f } };
const TScheduleTask AEnemySchedule::ms_aTaunt[] = { { 9, 0.0f }, { 31, -1.0f }, { 13, 0.5f } };
const TScheduleTask AEnemySchedule::ms_aStareAtEnemy[] = { { 32, 2.0f } };
const TScheduleTask AEnemySchedule::ms_aGotoScout[] = { { 33, -1.0f } };
const TScheduleTask AEnemySchedule::ms_aHidden[] = { { 35, 10.0f } };
const TScheduleTask AEnemySchedule::ms_aStunned[] = { { 34, -1.0f } };
const TScheduleTask AEnemySchedule::ms_aFall[] = { { 36, -1.0f } };
const TScheduleTask AEnemySchedule::ms_aChargeWayPoints[] = { { 37, -1.0f } };

void AEnemySchedule::InitialiseStatic()
{
    s_aSchedules.m_iBase = 25;
    s_aSchedules.m_aEntries[25 - s_aSchedules.m_iBase].Set(25, ms_aSpawn, 2, 3, "ENEMYSCHEDULE_Spawn");
    s_aSchedules.m_aEntries[26 - s_aSchedules.m_iBase].Set(26, ms_aStationaryAttack, 4, 2, "ENEMYSCHEDULE_StationaryAttack");
    s_aSchedules.m_aEntries[27 - s_aSchedules.m_iBase].Set(27, ms_aSurroundEnemy, 4, 1, "ENEMYSCHEDULE_SurroundEnemy");
    s_aSchedules.m_aEntries[29 - s_aSchedules.m_iBase].Set(29, ms_aTaunt, 3, 0, "ENEMYSCHEDULE_Taunt");
    s_aSchedules.m_aEntries[28 - s_aSchedules.m_iBase].Set(28, ms_aStareAtEnemy, 1, 0, "ENEMYSCHEDULE_StareAtEnemy");
    s_aSchedules.m_aEntries[30 - s_aSchedules.m_iBase].Set(30, ms_aGotoScout, 1, 1, "ENEMYSCHEDULE_GotoScout");
    s_aSchedules.m_aEntries[31 - s_aSchedules.m_iBase].Set(31, ms_aHidden, 1, 2, "ENEMYSCHEDULE_Hidden");
    s_aSchedules.m_aEntries[32 - s_aSchedules.m_iBase].Set(32, ms_aStunned, 1, 0, "ENEMYSCHEDULE_Stunned");
    s_aSchedules.m_aEntries[33 - s_aSchedules.m_iBase].Set(33, ms_aFall, 1, 3, "ENEMYSCHEDULE_Fall");
    s_aSchedules.m_aEntries[34 - s_aSchedules.m_iBase].Set(34, ms_aChargeWayPoints, 1, 1, "ENEMYSCHEDULE_ChargeWayPoints");
}

// NonMatching: the same code, but the original shares the ends of the cases
// ("return TFALSE", OnTaskFinished(x, TFALSE), GetSurroundPoint) in other
// places (docs/units/Unk7F0D2C6C.md).
TBOOL AEnemySchedule::StartTask(TINT a_eTask)
{
    m_iNumPaths = 0;
    switch (a_eTask) {
    case 29:
        if (m_pEnemyBehaviour->GetSelectedEnemy())
            return m_pEnemyBehaviour->ChooseAttack(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), TTRUE, TFALSE) != -1;
        return TFALSE;
    case 11:
        m_pEnemyBehaviour->UpdateEnemyList(0.0f);
        if (m_pEnemyBehaviour->GetSelectedEnemy()) {
            if (m_pEnemyBehaviour->GetSelectEnemyType() == 1 &&
                !AEnemyManager::ms_pSingleton->StartAttack(GetEnemy(), m_pEnemyBehaviour->GetSelectedEnemy()))
                return TFALSE;
            GetEnemy()->StartStatesForTask(11);
            if (!GetEnemy()->m_bAttackFailed)
                break;
            GetEnemy()->m_bAttackFailed = TFALSE;
            OnTaskFailed(11);
        }
        return TFALSE;
    case 32:
        return m_pEnemyBehaviour->FaceSelectedEnemy(TFALSE);
    case 28:
    case 31:
    case 34:
    case 35:
    case 36:
        GetEnemy()->StartStatesForTask(a_eTask);
        break;
    case 30:
        break;
    case 17:
        AAISchedule::StartTask(17);
        break;
    case 1: {
        TVector4 vPoint;
        if (m_pEnemyBehaviour->IsNearLeader()) {
            OnTaskFinished(1, TFALSE);
            break;
        }
        if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, m_pEnemyBehaviour->m_pLeader, GetEnemy()->GetLeaderRange(), TTRUE, TTRUE, TFALSE,
                                                TTRUE, TVector4::VEC_ZERO) == 0) {
            m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                     TNULL, 0, 0);
            break;
        }
        return TFALSE;
    }
    case 33:
        if (m_pEnemyBehaviour->Unk7F0D1680()) {
            OnTaskFinished(33, TFALSE);
            break;
        } else {
            TVector4 vPoint = GetEnemy()->GetPosition() - m_pEnemyBehaviour->m_pUnkDC->GetPosition();
            vPoint.NormaliseXZ();
            // Not used: the original takes the direction for the point.
            TFLOAT fDistance = 1.0f;
            TVector4 vGoal = m_pEnemyBehaviour->m_pUnkDC->GetPosition() + vPoint;
            if (m_pEnemyBehaviour->EntityGroundPosition(&vPoint, fDistance, GetEntity()->GetCollisionObject(), 0)) {
                m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f,
                                                                                         TFALSE, TNULL, 0, 0);
                break;
            }
            return TFALSE;
        }
    case 2: {
        if (m_pGroundGoalJob) {
            if (m_pGroundGoalJob->IsReady()) {
                TBOOL bSuccessful = m_pGroundGoalJob->IsSuccessful();
                CancelPathBuildJob();
                if (bSuccessful)
                    GetEnemy()->StartStatesForTask(2);
                else
                    OnTaskFailed(2);
            }
            break;
        }
        if (TVector4::DistanceSq(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), GetEntity()->GetPosition()) >= GetEnemy()->GetFleeRange() * GetEnemy()->GetFleeRange()) {
            OnTaskFinished(2, TFALSE);
            break;
        }
        TVector4 vPoint;
        if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, TNULL, GetEnemy()->GetFleeRange(), TTRUE, TTRUE, TFALSE, TTRUE,
                                                TVector4::VEC_ZERO) != 0)
            return TFALSE;
        m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                 TNULL, 0, 0);
        break;
    }
    case 37: {
        TVector4 vPoint = GetEnemy()->GetPathPoint();
        if (!(vPoint == TVector4::VEC_ZERO)) {
            m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                     TNULL, 0, 0);
            break;
        }
        return TFALSE;
    }
    case 10:
        if (!m_pEnemyBehaviour->GetSelectedEnemy())
            return TFALSE;
        return m_pEnemyBehaviour->ChooseAttack(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), TTRUE, TTRUE) != -1;
    case 8: {
        if (!m_pEnemyBehaviour->GetSelectedEnemy())
            return TFALSE;
        if (m_pEnemyBehaviour->WithinAttackRange(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), -1)) {
            OnTaskFinished(8, TFALSE);
            break;
        }
        TVector4 vPoint;
        if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, TNULL, -1.0f, TTRUE, TTRUE, TFALSE, TTRUE, TVector4::VEC_ZERO) == 0) {
            m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                     TNULL, 0, 0);
            break;
        }
        return TFALSE;
    }
    default:
        return AAISchedule::StartTask(a_eTask);
    }
    return TTRUE;
}

void AEnemySchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case 29:
        OnTaskFinished(29, TFALSE);
        break;
    case 11:
        if (GetEnemy()->m_bAttackFailed) {
            GetEnemy()->m_bAttackFailed = TFALSE;
            OnTaskFailed(11);
            m_pEnemyBehaviour->m_iSurroundResult = -1;
        }
        // fall through
    case 34:
        if (GetEnemy()->HasFinishedTask(a_eTask))
            OnTaskFinished(a_eTask, TFALSE);
        break;
    case 31:
        m_pEnemyBehaviour->FaceSelectedEnemy(TFALSE);
        if (m_pEnemyBehaviour->ChooseAttack(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), TTRUE, TFALSE) != -1)
            OnTaskFinished(31, TTRUE);
        else if (GetEnemy()->HasFinishedTask(31))
            OnTaskFinished(31, TFALSE);
        break;
    case 28:
    case 36:
        if (GetEnemy()->HasFinishedTask(a_eTask))
            OnTaskFinished(a_eTask, TFALSE);
        break;
    case 35:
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
    case 1: {
        TVector4 vPoint;
        if (HasPathBuildJob(1))
            break;
        if (IsTaskTimedOut() || !m_pEnemyBehaviour->HasLeader() || m_pEnemyBehaviour->IsLeader()) {
            OnTaskFailed(a_eTask);
            break;
        }
        m_fRepathTimer -= a_fDeltaTime;
        if (m_fRepathTimer <= 0.0f) {
            m_fRepathTimer = GetGotoAttackTimeUpdate();
            if (m_pEnemyBehaviour->IsNearLeader()) {
                OnTaskFinished(1, TFALSE);
            } else if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, m_pEnemyBehaviour->m_pLeader, GetEnemy()->GetLeaderRange(), TTRUE,
                                                           TTRUE, TFALSE, TTRUE, TVector4::VEC_ZERO) != 0) {
                OnTaskFailed(1);
            } else {
                m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f,
                                                                                         TFALSE, TNULL, 0, 0);
            }
        } else {
            UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        }
        break;
    }
    case 33: {
        TVector4 vPoint;
        if (HasPathBuildJob(a_eTask))
            break;
        if (IsTaskTimedOut()) {
            OnTaskFailed(a_eTask);
            break;
        }
        m_fRepathTimer -= a_fDeltaTime;
        if (m_fRepathTimer <= 0.0f) {
            TINT iResult = m_pEnemyBehaviour->GetSurroundPoint(vPoint, m_pEnemyBehaviour->m_pUnkDC, GetEnemy()->GetLeaderRange(), TTRUE,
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
    case 8: {
        TVector4 vPoint;
        if (HasPathBuildJob(8))
            break;
        if (IsTaskTimedOut()) {
            OnTaskFailed(8);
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
    case 37: {
        if (HasPathBuildJob(37))
            break;
        if (m_pEnemyBehaviour->GetSelectedEnemy()) {
            OnTaskFinished(37, TFALSE);
            break;
        }
        TVector4 vPoint = GetEnemy()->GetPathPoint();
        if (TVector4::VEC_ZERO == vPoint) {
            OnTaskFailed(37);
        } else if (TVector4::DistanceSq(vPoint, GetEnemy()->GetPosition()) < 0.9f) {
            TBOOL bLast = GetEnemy()->IsAtLastPathPoint();
            GetEnemy()->NextPathPoint();
            if (!bLast) {
                vPoint = GetEnemy()->GetPathPoint();
                m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f,
                                                                                         TFALSE, TNULL, 0, 0);
            } else {
                OnTaskFinished(37, TFALSE);
            }
        } else {
            UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        }
        break;
    }
    case 32:
        m_pEnemyBehaviour->FaceSelectedEnemy(TFALSE);
        if (m_pEnemyBehaviour->ChooseAttack(m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), TTRUE, TFALSE) != -1)
            OnTaskFinished(32, TTRUE);
        else if (IsTaskTimedOut())
            OnTaskFinished(32, TFALSE);
        break;
    case 13:
        if (IsTaskTimedOut() || m_pEnemyBehaviour->GetSelectedEnemy())
            OnTaskFinished(13, TFALSE);
        break;
    case 15:
        if (GetEnemy()->HasFinishedTask(15) || m_pEnemyBehaviour->GetSelectedEnemy())
            OnTaskFinished(15, TFALSE);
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
    case 37:
        m_pNavigator->ClearGoal(TTRUE);
        break;
    case 8:
        m_pEnemyBehaviour->UpdateFrustration(TFALSE);
        // fall through
    case 2:
        m_pNavigator->ClearGoal(TTRUE);
        break;
    case 11:
        if (m_pEnemyBehaviour->GetSelectEnemyType() == 1)
            AEnemyManager::ms_pSingleton->StopAttack(GetEnemy(), m_pEnemyBehaviour->GetSelectedEnemy());
        break;
    case 13:
        break;
    }
    AAISchedule::OnTaskFailed(a_eTask);
}

void AEnemySchedule::OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance)
{
    m_fTaskTimeOverride = -1.0f;
    switch (a_eTask) {
    case 37:
        m_pNavigator->ClearGoal(TTRUE);
        break;
    case 8:
        m_pEnemyBehaviour->UpdateFrustration(TTRUE);
        // fall through
    case 2:
        m_pNavigator->ClearGoal(TTRUE);
        break;
    case 11:
        if (m_pEnemyBehaviour->GetSelectEnemyType() == 1)
            AEnemyManager::ms_pSingleton->StopAttack(GetEnemy(), m_pEnemyBehaviour->GetSelectedEnemy());
        break;
    case 17:
        GetEnemy()->ReleaseToWrapper();
        break;
    case 13:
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
    if (a_eSchedule >= s_aSchedules.m_iBase)
        bInRange = a_eSchedule < s_aSchedules.m_iBase + NUM_SCHEDULES;
    if (bInRange)
        return &s_aSchedules.m_aEntries[a_eSchedule - s_aSchedules.m_iBase];
    return AAISchedule::TranslateSchedule(a_eSchedule);
}

TScheduleTable<AEnemySchedule::NUM_SCHEDULES> s_aSchedules;

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AEnemySchedule_Stripped()
{
    return -1.0f;
}

inline TUINT32 AEnemySchedule::IsEnabled() const { return !AStaticCVars::cvDisableEnemyAI.GetBool() && m_bEnabled; }
