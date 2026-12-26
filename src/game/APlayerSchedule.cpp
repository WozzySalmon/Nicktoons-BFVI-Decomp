// Unit 0x7F10F4CC-0x7F110A9C: APlayerSchedule (include/game/APlayerSchedule.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAIHint.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/ABuildPathJob.h"
#include "game/AEnemy.h"
#include "game/APathfindingComponent.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerEntity.h"
#include "game/APlayerSchedule.h"
#include "game/AStaticCVars.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/APlayerSettings.h"
#include "game/APlayerManager.h"
#include "toshi/TMath.h"
#include "toshi/TCollision.h"
#include "game/AMoveConstants.h"


extern TScheduleTable<APlayerSchedule::NUM_SCHEDULES> s_aPlayerSchedules;

// It runs when the player it follows is farther away than this.
static TFLOAT s_fRunDistance = 3.0f;

APlayerSchedule::APlayerSchedule(ABaseEntity *a_pEntity)
    : AAISchedule(a_pEntity)
{
    m_pPlayerBehaviour = TNULL;
    m_pAvoidEntity = TNULL;
    m_vAvoidDirection = TVector4::VEC_ZERO;
    m_pPlayerBehaviour = (APlayerBehaviour *)GetPlayer()->GetBehaviour();
}

APlayerSchedule::~APlayerSchedule() {}

// Each schedule's tasks: the task's number and its time (-1: no limit).
const TScheduleTask APlayerSchedule::ms_aCower[] = { { TASK_Cower, -1.0f } };
const TScheduleTask APlayerSchedule::ms_aInteractLever[] = { { TASK_WalkToHint, 3.0f }, { TASK_InteractLever, -1.0f } };
const TScheduleTask APlayerSchedule::ms_aAIHint[] = { { TASK_GoToHint, -1.0f }, { TASK_Hint, -1.0f } };
const TScheduleTask APlayerSchedule::ms_aGoToRun[] = { { TASK_GoToRun, 1.5f } };
const TScheduleTask APlayerSchedule::ms_aGoToWalk[] = { { TASK_GoToWalk, 1.5f } };
const TScheduleTask APlayerSchedule::ms_aCelebrate[] = { { BASETASK_Stop, 0.0f }, { TASK_CelebrateWait, 0.3f }, { TASK_Celebrate, -1.0f } };
const TScheduleTask APlayerSchedule::ms_aAvoidPlayer[] = { { TASK_AvoidPlayer, 1.5f } };

void APlayerSchedule::InitialiseStatic()
{
    s_aPlayerSchedules.m_iBase = PLAYERSCHEDULE_Cower;
    s_aPlayerSchedules.m_aEntries[13 - s_aPlayerSchedules.m_iBase].Set(13, ms_aCower, 1, 0, "PLAYERSCHEDULE_Cower");
    s_aPlayerSchedules.m_aEntries[14 - s_aPlayerSchedules.m_iBase].Set(14, ms_aInteractLever, 2, 6, "PLAYERSCHEDULE_InteractLever");
    s_aPlayerSchedules.m_aEntries[20 - s_aPlayerSchedules.m_iBase].Set(20, ms_aAIHint, 2, 0, "PLAYERSCHEDULE_AIHint");
    s_aPlayerSchedules.m_aEntries[18 - s_aPlayerSchedules.m_iBase].Set(18, ms_aGoToRun, 1, 2, "PLAYERSCHEDULE_GoToRun");
    s_aPlayerSchedules.m_aEntries[19 - s_aPlayerSchedules.m_iBase].Set(19, ms_aGoToWalk, 1, 2, "PLAYERSCHEDULE_GoToWalk");
    s_aPlayerSchedules.m_aEntries[21 - s_aPlayerSchedules.m_iBase].Set(21, ms_aCelebrate, 3, 2, "PLAYERSCHEDULE_Celebrate");
    s_aPlayerSchedules.m_aEntries[22 - s_aPlayerSchedules.m_iBase].Set(22, ms_aAvoidPlayer, 1, 1, "PLAYERSCHEDULE_AvoidPlayer");
}

TBOOL APlayerSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case BASETASK_GotoLeader: {
        m_pLeader = APlayerManager::ms_pSingleton->GetClosestCharacter(GetEntity()->GetPosition(), TTRUE);
        GetPlayer()->StartStatesForTask(BASETASK_Idle);
        m_bNextPath = TFALSE;
        m_bFollowNextPath = TFALSE;
        m_pNavigator->InvalidatePaths();
        TVector4 vGoal;
        if (m_pPlayerBehaviour->GetFollowPoint(vGoal, m_pLeader) && StartPathBuildJob(GetEntity()->GetPosition(), vGoal, TFALSE))
            break;
        CancelPathBuildJob();
        return TFALSE;
    }
    case BASETASK_Flee:
        if (m_pPlayerBehaviour->m_pAttacker)
            ((AEnemy *)m_pPlayerBehaviour->m_pAttacker)->ForgetEnemy(GetPlayer());
        return AAISchedule::StartTask(BASETASK_Flee);
    case TASK_WalkToHint:
    case TASK_GoToHint: {
        TVector4 vPosition;
        TVector4 vFacing;
        m_pPlayerBehaviour->GetHintPlace(vPosition, vFacing);
        m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(
            GetEntity()->GetPosition(), vPosition, a_eTask == TASK_GoToHint ? 1.0f : 0.0001f, TFALSE,
            a_eTask != TASK_GoToHint ? &vFacing : TNULL, 0, 0);
        break;
    }
    case TASK_Hint:
        GetPlayer()->StartStatesForTask(TASK_Hint);
        if (m_pPlayerBehaviour->m_pHint && (m_pPlayerBehaviour->m_pHint->m_uiFlags & AAIHint::Flag_UseOnce))
            m_pPlayerBehaviour->m_pHint->ClearHash();
        break;
    case TASK_Cower:
    case TASK_InteractLever:
        GetPlayer()->StartStatesForTask(a_eTask);
        break;
    case TASK_GoToRun:
    case TASK_GoToWalk:
    case TASK_CelebrateWait:
    case TASK_Celebrate:
        GetPlayer()->StartStatesForTask(a_eTask);
        break;
    case BASETASK_Block: {
        AGndMotorComponent *pMotor = GetPlayer()->GetMotor();
        TVector4 vVelocity = GetPlayer()->GetRecoilVelocity();
        pMotor->Launch(vVelocity, GetPlayer()->GetRecoilTime(), 0.0f, TFALSE);
        AAISchedule::StartTask(BASETASK_Block);
        break;
    }
    case TASK_AvoidPlayer: {
        TVector4 vGoal;
        if (GetAvoidPosition(m_vAvoidDirection, m_pAvoidEntity, vGoal))
            m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vGoal, 0.01f, TFALSE,
                                                                                     TNULL, 0, 0);
        break;
    }
    default:
        return AAISchedule::StartTask(a_eTask);
    }
    return TTRUE;
}

void APlayerSchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case BASETASK_Idle:
        m_pAvoidEntity = TNULL;
        m_vAvoidDirection = TVector4::VEC_ZERO;
        if (FindPlayerToAvoid(m_vAvoidDirection, m_pAvoidEntity)) {
            OnTaskFinished(BASETASK_Idle, TTRUE);
            StartSchedule(PLAYERSCHEDULE_AvoidPlayer);
        } else {
            AAISchedule::UpdateTask(BASETASK_Idle, a_fDeltaTime);
        }
        break;
    case TASK_Cower:
    case TASK_InteractLever:
    case TASK_Celebrate:
        if (GetPlayer()->HasFinishedTask(a_eTask))
            OnTaskFinished(a_eTask, TFALSE);
        break;
    case TASK_Hint: {
        AAIHint *pHint = m_pPlayerBehaviour->m_pHint;
        if (!pHint)
            break;
        if (!m_pPlayerBehaviour->CanUseHint(pHint)) {
            OnTaskFinished(TASK_Hint, TFALSE);
        } else if (pHint->m_uiFlags & AAIHint::Flag_FacePlayer) {
            APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetClosestCharacter(GetEntity()->GetPosition(), TTRUE);
            if (!pPlayer) {
                OnTaskFailed(TASK_Hint);
            } else {
                TVector4 vDirection = pPlayer->GetPosition() - GetEntity()->GetPosition();
                vDirection.NormaliseXZ();
                if (TVector4::DotProductXZ((const TVector4 &)GetEntity()->GetTransform().m_f31, vDirection) < 0.75f)
                    GetEntity()->GetPathfinding()->GetNavigator()->FaceDirection(vDirection);
            }
        }
        break;
    }
    case BASETASK_GotoLeader: {
        if (m_pGroundGoalJob) {
            if (m_pGroundGoalJob->IsReady()) {
                TBOOL bSuccessful = m_pGroundGoalJob->IsSuccessful();
                m_pPlayerBehaviour->m_iGroundGoalResult = m_pGroundGoalJob->m_eResult;
                CancelPathBuildJob();
                if (!bSuccessful) {
                    OnTaskFailed(BASETASK_GotoLeader);
                    break;
                }
                m_fGotoAttackTimer = 2.5f;
                if (!m_bNextPath)
                    GetPlayer()->StartStatesForTask(BASETASK_GotoLeader);
                else
                    m_bFollowNextPath = TTRUE;
            } else if (!m_bNextPath) {
                break;
            }
        }
        m_fGotoAttackTimer -= a_fDeltaTime;
        if (TVector4::DistanceSq(m_pLeader->GetPosition(), GetEntity()->GetPosition()) > s_fRunDistance * s_fRunDistance)
            GetPlayer()->GetMotor()->m_fSpeed = APlayerEntity::ms_pData->m_fCatchUpSpeed;
        else
            GetPlayer()->GetMotor()->m_fSpeed = APlayerEntity::ms_pData->m_fRunSpeed;
        if (m_pNavigator->IsNearEndGoal(2.0f) && !m_bNextPath && GetPlayer()->GetMotor()->IsOnGround(g_fOnGroundTime) == TTRUE) {
            APlayerEntity *pLeader = APlayerManager::ms_pSingleton->GetClosestCharacter(GetEntity()->GetPosition(), TTRUE);
            if (pLeader && pLeader->GetPosition().IsEqual(m_pPlayerBehaviour->m_vFollowedPosition) != TTRUE) {
                m_pLeader = pLeader;
                m_fGotoAttackTimer = GetGotoAttackTimeUpdate();
                TVector4 vGoal;
                if (m_pPlayerBehaviour->GetFollowPoint(vGoal, m_pLeader)) {
                    TVector4 vStart;
                    TBOOL bNearEnd = m_pNavigator->IsNearEndGoal(2.0f);
                    if (bNearEnd)
                        m_pNavigator->GetEndGoal(vStart);
                    else
                        vStart = GetEntity()->GetPosition();
                    if (!StartPathBuildJob(vStart, vGoal, bNearEnd))
                        OnTaskFailed(a_eTask);
                    if (!bNearEnd)
                        GetPlayer()->StartStatesForTask(BASETASK_Idle);
                    else
                        m_bNextPath = TTRUE;
                }
            }
        }
        if (UpdateNavigatorGoal(a_fDeltaTime, TTRUE, m_bFollowNextPath) == 2) {
            m_bNextPath = TFALSE;
            m_bFollowNextPath = TFALSE;
            GetPlayer()->StartStatesForTask(a_eTask);
        }
        break;
    }
    case TASK_WalkToHint:
    case TASK_GoToHint:
    case TASK_AvoidPlayer:
        if (m_pGroundGoalJob) {
            if (m_pGroundGoalJob->IsReady()) {
                TBOOL bSuccessful = m_pGroundGoalJob->IsSuccessful();
                CancelPathBuildJob();
                if (bSuccessful)
                    GetPlayer()->StartStatesForTask(a_eTask);
                else
                    OnTaskFailed(a_eTask);
            }
        } else if (IsTaskTimedOut()) {
            OnTaskFailed(a_eTask);
        } else {
            UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        }
        break;
    case TASK_GoToRun:
    case TASK_GoToWalk:
        if (GetPlayer()->HasFinishedTask(a_eTask))
            OnTaskFinished(a_eTask, TFALSE);
        break;
    case TASK_CelebrateWait:
        if (IsTaskTimedOut())
            OnTaskFinished(TASK_CelebrateWait, TFALSE);
        break;
    default:
        AAISchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

void APlayerSchedule::OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance)
{
    if (a_eTask == BASETASK_GotoLeader)
        GetPlayer()->GetMotor()->m_fSpeed = APlayerEntity::ms_pData->m_fRunSpeed;
    CancelPathBuildJob();
    AAISchedule::OnTaskFinished(a_eTask, a_bNoAdvance);
}

void APlayerSchedule::OnTaskFailed(TINT a_eTask)
{
    switch (a_eTask) {
    case BASETASK_GotoLeader:
        GetPlayer()->GetMotor()->m_fSpeed = APlayerEntity::ms_pData->m_fRunSpeed;
        break;
    case BASETASK_GotoAttack:
        if (m_pPlayerBehaviour->GetSelectedEnemy() &&
            m_pPlayerBehaviour->IsInAttackRange(m_pPlayerBehaviour->GetSelectedEnemy()->GetPosition(), 0)) {
            OnTaskFinished(BASETASK_GotoAttack, TFALSE);
            return;
        }
        break;
    }
    CancelPathBuildJob();
    AAISchedule::OnTaskFailed(a_eTask);
}

TBOOL APlayerSchedule::GetAvoidPosition(const TVector4 &a_rcDirection, ABaseEntity *a_pEntity, TVector4 &a_rvPosition)
{
    TVector4 vSide;
    vSide.CrossProduct(a_rcDirection, TVector4::VEC_POSY);
    TVector4 vCross;
    TVector4 vDirection;
    vDirection = GetEntity()->GetPosition() - a_pEntity->GetPosition();
    vCross.CrossProduct(vDirection, a_rcDirection);
    if (vCross.y < 0.0f)
        vSide.Negate3(vSide);

    AAIMoveProbe *pMoveProbe = GetEntity()->GetPathfinding()->GetMoveProbe();
    const TVector4 &rcPosition = GetEntity()->GetPosition();
    TFLOAT fRadius = TMath::Max(a_pEntity->GetCollisionObject()->GetHalfSize().x, a_pEntity->GetCollisionObject()->GetHalfSize().z);
    vDirection.NormaliseXZ();
    for (TINT i = 0; i < 3; i++) {
        TVector4 vGoal;
        switch (i) {
        case 0:
            vGoal = rcPosition + vSide;
            break;
        case 1:
            vGoal = rcPosition - vSide;
            break;
        case 2:
            vGoal = rcPosition + a_rcDirection;
            break;
        default:
            return TFALSE;
        }
        switch (pMoveProbe->CheckGroundMove(rcPosition, vGoal, 0)) {
        case AAIMoveProbe::PROBERESULT_None:
        case AAIMoveProbe::PROBERESULT_PushableObject:
        case AAIMoveProbe::PROBERESULT_Object:
            if (TVector4::DistanceSq(rcPosition, vGoal) < fRadius * fRadius)
                break;
        case AAIMoveProbe::PROBERESULT_Clear:
            a_rvPosition = vGoal;
            return TTRUE;
        case AAIMoveProbe::PROBERESULT_Wall:
        case AAIMoveProbe::PROBERESULT_NoGround:
            break;
        }
    }
    return TFALSE;
}

TBOOL APlayerSchedule::FindPlayerToAvoid(TVector4 &a_rvDirection, ABaseEntity *&a_rpPlayer)
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    TBOOL bHit = TFALSE;
    const TFLOAT fMaxTime = 1.0f;
    const TFLOAT fTimeStep = 0.25f;
    for (TINT i = 0; i < pPlayers->m_oPlayers.Size(); i++) {
        APlayerEntity *pPlayer = pPlayers->GetPlayerAt(i)->m_pPlayer;
        TVector4 vVelocity = pPlayer->GetMotor()->GetVelocity();
        if (TVector4::VEC_ZERO == vVelocity)
            continue;
        TVector4 vPosition;
        TVector4 vCenter;
        TVector4 vHalfSize;
        if (TVector4::DotProductXZ(vVelocity, GetEntity()->GetPosition() - pPlayer->GetPosition()) < 0.0f)
            continue;
        vCenter = pPlayer->GetCollisionObject()->GetCenter();
        vHalfSize = pPlayer->GetCollisionObject()->GetHalfSize();
        vHalfSize *= 1.1f;
        TFLOAT fTime = 0.0f;
        do {
            fTime += fTimeStep;
            vPosition = vCenter + vVelocity * fTime;
            bHit = TCollision::AABBvsAABB(vPosition, vHalfSize, GetEntity()->GetCollisionObject()->GetCenter(),
                               GetEntity()->GetCollisionObject()->GetHalfSize());
            if (bHit) {
                a_rvDirection = vVelocity;
                a_rvDirection.Normalise();
                a_rpPlayer = pPlayer;
                break;
            }
        } while (fTime < fMaxTime);
        if (bHit)
            break;
    }
    return bHit;
}

APlayerEntity *APlayerSchedule::GetPlayer() const { return (APlayerEntity *)m_pOwner; }

TBOOL APlayerSchedule::StartPathBuildJob(const TVector4 &a_rcStart, const TVector4 &a_rcGoal, TBOOL a_bAuxPath)
{
    m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(a_rcStart, a_rcGoal, 0.01f, TFALSE, TNULL, 0, a_bAuxPath);
    return TTRUE;
}

TScheduleEntry *APlayerSchedule::TranslateSchedule(TINT a_eSchedule)
{
    TBOOL bInRange = TFALSE;
    if (a_eSchedule >= s_aPlayerSchedules.m_iBase)
        bInRange = a_eSchedule < s_aPlayerSchedules.m_iBase + NUM_SCHEDULES;
    if (bInRange)
        return &s_aPlayerSchedules.m_aEntries[a_eSchedule - s_aPlayerSchedules.m_iBase];
    return AAISchedule::TranslateSchedule(a_eSchedule);
}

TScheduleTable<APlayerSchedule::NUM_SCHEDULES> s_aPlayerSchedules;

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APlayerSchedule_Stripped()
{
    return -1.0f;
}

inline TUINT32 APlayerSchedule::IsEnabled() const { return !AStaticCVars::cvDisablePlayerAI.GetBool() && m_bEnabled; }
inline TFLOAT APlayerSchedule::GetAttackRecoverTime() { return 0.0f; }
inline TFLOAT APlayerSchedule::GetGotoAttackTimeLimit() { return 3.5f; }
inline TFLOAT APlayerSchedule::GetGotoAttackTimeUpdate() { return 0.3f; }
