// Unit 0x7F0CC5C4-0x7F0CF19C: AEnemy (OpenToshi's is a later version).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAIMoveProbe.h"
#include "game/APickupData.h"
#include "game/AAISchedule.h"
#include "game/AEnemy.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEntityComponents.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/APathfindingComponent.h"
#include "game/APickupSolid.h"
#include "game/APlayerEntity.h"
#include "game/APropTriggerEnemyGroup.h"
#include "game/AStaticCVars.h"
#include "game/ACollisionObject.h"
#include "game/AAttackMessage.h"
#include "game/AGndMotorComponent.h"
#include "game/AWaypointData.h"
#include "game/AEnemyManager.h"
#include "toshi/TMath.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TModelSceneObject.h"
#include "game/APlayer.h"
#include "game/AEnemySchedule.h"
#include "game/APickupTypes.h"
#include "game/AMoveConstants.h"
#include "toshi/TMathConstants.h"
#include "game/ACollisionMasks.h"


// What the pickups that are dropped by enemies get (game/RandomVelocity.cpp).
TVector4 RandomVelocity(TINT a_iMinDivisor, TFLOAT a_fSpeed, TFLOAT a_fLift, TINT a_iMaxDivisor) __asm__("RandomVelocity__Fiffi");

TDEFINE_CLASS_NORUNTIME(AEnemy, ACharEntity, 0x10000, 1);

AEnemy::AEnemy()
    : m_uiEnemyFlags(0), m_fFidgetTimer(0.0f), m_pSpawner(TNULL), m_vJump(TVector4::VEC_ZERO), m_fJumpTime(0.0f), m_fFallTime(0.0f),
      m_fClosestEnemyDist(g_fMaxFloat), m_iPickupType(PICKUPTYPE_BoarTusks), m_iNumPickups(1), m_fActiveTime(0.0f), m_pTrigger(TNULL), m_pPath(TNULL),
      m_iPathStart(-1), m_iPathPoint(-1), m_bPathLoops(TFALSE), m_oShadow(TFALSE, 1.0f)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Enemy;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_AI;
    m_uiLODFlags |= LODFLAG_CanTimeOut;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
}

AEnemy::~AEnemy() {}

void AEnemy::Create()
{
    ACharEntity::Create();
    GetModelComponent()->m_pModelInstance->m_pSceneObject->m_TransformObject.SetMatrix(TMatrix44::IDENTITY);
    GetPathfinding()->m_fJumpSpeed = 0.0f;
    SetUseNetwork(TTRUE);
}

void AEnemy::PostCreate() {}

void AEnemy::OnDataLoad() { ((AEnemyBehaviour *)GetBehaviour())->Unk7F0CF250(); }

void AEnemy::ReleaseToWrapper()
{
    if (m_pTrigger)
        m_pTrigger->ReleaseEnemy(this);
    AEnemyManager::ms_pSingleton->ReleaseEnemy(this);
}

void AEnemy::SetActive(TBOOL a_bActive, TBOOL a_bHidden)
{
    SetEnemyFlag(ENEMYFLAG_Active, a_bActive);
    SetHash(a_bActive);
    SetVisible(a_bActive);
    if (a_bActive == TTRUE) {
        SetState(STATE_Idle);
        InitialiseComponents();
        m_iHealth = GetMaxLife();
        m_iRecoil = RECOIL_Unset;
        m_iCollisionMask = CollisionMask_Enemies;
        m_pCollision->m_iGroups = CollisionMask_Solid;
        SetAlpha(1.0f);
        ResetCollisionFlags();
    } else {
        GetMotor()->ResetComponent();
        GetPathfinding()->ResetComponent();
        GetBehaviour()->ResetComponent();
        GetSchedule()->ResetComponent();
        GetFXBreakpointComponent()->ResetComponent();
        m_pSpawner = TNULL;
    }
}

void AEnemy::Tick(TFLOAT a_fDeltaTime)
{
    if (HasEnemyFlag(ENEMYFLAG_Active)) {
        UpdateActiveTime(a_fDeltaTime);
        switch (GetFlags() & AEntityFlags::LOD_Mask) {
        case AEntityFlags::LOD_Low:
            UpdateLowLOD(a_fDeltaTime);
            return;
        case AEntityFlags::LOD_Medium:
            UpdateMediumLOD(a_fDeltaTime);
            break;
        }
        ACharEntity::Tick(a_fDeltaTime);
        UpdateFacing(a_fDeltaTime);
        if (IsFlagged(AEntityFlags::FLAG_Visible))
            m_oShadow.Update(GetPosition(), GetCollisionObject(), IsFlagged(AEntityFlags::FLAG_Moved));
        UpdateFallTime(a_fDeltaTime);
    }
}

void AEnemy::SetVisible(TBOOL a_bVisible)
{
    ACharEntity::SetVisible(a_bVisible);
    m_oShadow.SetVisible(a_bVisible);
}

void AEnemy::SetShadowHidden(TBOOL a_bHidden) { m_oShadow.SetHidden(a_bHidden); }

void AEnemy::UpdateLowLOD(TFLOAT a_fDeltaTime)
{
    if (IsDead())
        ReleaseToWrapper();
}

void AEnemy::UpdateMediumLOD(TFLOAT a_fDeltaTime)
{
    GetModelComponent()->SetTransform(m_oMatrix);
    if (IsDead())
        ReleaseToWrapper();
}

void AEnemy::OnLODChanging(TINT a_iLOD)
{
    if ((GetFlags() & AEntityFlags::LOD_Mask) != a_iLOD) {
        switch (a_iLOD) {
        case AEntityFlags::LOD_High:
            AEnemyManager::ms_pSingleton->OnLODChanging(this, AEntityFlags::LOD_High);
            break;
        case AEntityFlags::LOD_Low:
            GetBehaviour()->SetSelectedEnemy(TNULL);
            break;
        }
    }
    ACharEntity::OnLODChanging(a_iLOD);
}

void AEnemy::UpdateActiveTime(TFLOAT a_fDeltaTime)
{
    if (HasLODFlag(LODFLAG_CanTimeOut) == TTRUE) {
        if ((GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High) {
            if (!HasLODFlag(LODFLAG_InactiveTimedOut)) {
                m_fActiveTime += a_fDeltaTime;
                if (m_fActiveTime >= AEnemyManager::ms_pSingleton->m_pData->m_fMaxInactiveTime) {
                    OnInactiveTimeOut();
                    m_fActiveTime = 0.0f;
                }
            }
        } else if (HasLODFlag(LODFLAG_InactiveTimedOut) == TTRUE) {
            m_uiLODFlags &= ~LODFLAG_InactiveTimedOut;
            m_fActiveTime = 0.0f;
        }
    }
}

void AEnemy::OnInactiveTimeOut() { m_uiLODFlags |= LODFLAG_InactiveTimedOut; }

#define START_HIT_EFFECT(NAME)                                                                                   \
    if (AStaticCVars::cvEnableParticles.GetBool() == TTRUE && !(m_uiEnemyFlags & ENEMYFLAG_NoHitEffects)) {      \
        TParticleEffectManager *pManager = TParticleSystem::GetSingleton()->GetEffectManager();                  \
        TINT iEffect = pManager->FindEffect(NAME);                                                               \
        if (iEffect >= 0) {                                                                                      \
            TParticleEffectInstance *pEffect = pManager->StartEffect(pManager->GetEffect(iEffect));              \
            if (pEffect) {                                                                                       \
                TMatrix44 oTransform = TMatrix44::IDENTITY;                                                      \
                oTransform.SetTranslation(GetCollisionObject()->m_vCenter);                                             \
                pEffect->SetTransform(oTransform);                                                               \
            }                                                                                                    \
        }                                                                                                        \
    }

void AEnemy::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Walk:
        GetMotor()->m_fSpeed = GetWalkSpeed();
        break;
    case STATE_Run:
        GetMotor()->m_fSpeed = GetRunSpeed();
        break;
    case STATE_Recoil2:
    case STATE_Recoil3:
        START_HIT_EFFECT("Wpn_HitLight")
        break;
    case STATE_KnockUp:
    case STATE_BlownUp:
        START_HIT_EFFECT("Wpn_HitHeavy")
        break;
    }
}

void AEnemy::OnLeaveState(TINT a_iState)
{
    if (a_iState == STATE_Walk)
        GetMotor()->m_fSpeed = GetRunSpeed();
}

void AEnemy::OnRecoil(TINT a_iRecoil)
{
    switch (a_iRecoil) {
    case RECOIL_None:
        break;
    case RECOIL_1:
        SetState(STATE_Recoil1);
        break;
    case RECOIL_2:
        SetState(STATE_Recoil2);
        break;
    case RECOIL_3:
        SetState(STATE_Recoil3);
        break;
    case RECOIL_KnockUp:
        SetState(STATE_KnockUp);
        break;
    case RECOIL_BlownUp:
        SetState(STATE_BlownUp);
        break;
    }
}

TBOOL AEnemy::UpdateKnock(TFLOAT a_fDeltaTime)
{
    TINT iState = m_iEntityState;
    if (iState == STATE_KnockLand || iState == STATE_BlownLand) {
        if (HasStateTimedOut() == TTRUE) {
            if (iState == STATE_KnockLand)
                SetState(STATE_KnockGetUp);
            else
                SetState(STATE_BlownGetUp);
        }
    } else if (iState == STATE_KnockGetUp || iState == STATE_BlownGetUp || (iState >= STATE_Recoil1 && iState <= STATE_Recoil3)) {
        if (HasStateTimedOut() == TTRUE) {
            SetState(STATE_Idle);
            return TTRUE;
        }
    } else if (iState == STATE_KnockUp) {
        if (GetMotor()->m_vVelocity.y > -g_fEpsilon)
            SetState(STATE_KnockDown);
    } else if (iState == STATE_BlownUp) {
        if (GetMotor()->m_vVelocity.y > -g_fEpsilon)
            SetState(STATE_BlownDown);
    } else if (iState == STATE_KnockDown) {
        if (GetMotor()->IsOnGround(0.03f) == TTRUE)
            SetState(STATE_KnockLand);
    } else if (iState == STATE_BlownDown) {
        if (GetMotor()->IsOnGround(0.03f) == TTRUE)
            SetState(STATE_BlownLand);
    } else {
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AEnemy::StartJump(const TVector4 &a_rcTarget, TBOOL a_bNoMotor)
{
    AEnemyBehaviour *pBehaviour = (AEnemyBehaviour *)GetBehaviour();
    TVector4 vDirection;
    TVector4 vGoal;
    TVector4 vTarget = TVector4::VEC_ZERO;
    TFLOAT fDistance;
    if (TVector4::VEC_ZERO.IsEqual(a_rcTarget)) {
        if (pBehaviour->GetSelectedEnemy()) {
            vTarget = pBehaviour->GetEnemyPredictedPosition(TNULL, 0.2f, TNULL);
            pBehaviour->EntityGroundPosition(&vTarget, 5.0f, pBehaviour->GetSelectedEnemy()->GetCollisionObject(), 0);
            vDirection = vTarget - GetPosition();
            fDistance = vDirection.Magnitude();
            vDirection.Divide(fDistance);
            fDistance = TMath::Min(fDistance, GetJumpMax());
            fDistance = TMath::Max(fDistance, GetJumpMin());
        } else {
            vDirection = m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
            fDistance = GetJumpMin();
        }
        fDistance += GetJumpExtra();
        vGoal = GetPosition() + vDirection * fDistance;
    } else {
        vDirection = a_rcTarget - GetPosition();
        vDirection.Normalise();
        fDistance = TVector4::Distance(GetPosition(), a_rcTarget);
        vGoal = a_rcTarget;
    }
    GetPathfinding()->m_iCollisionFlags = GetPathfinding()->GetCollisionFlags() | 0x20;
    TINT iResult = GetPathfinding()->GetMoveProbe()->CheckGroundMove(GetPosition(), vGoal, GetPathfinding()->GetCollisionFlags());
    switch (iResult) {
    case AAIMoveProbe::PROBERESULT_None:
    case AAIMoveProbe::PROBERESULT_Object:
    case AAIMoveProbe::PROBERESULT_Wall:
    case AAIMoveProbe::PROBERESULT_NoGround:
        if (!CanJumpAnyway(vGoal, iResult)) {
            m_bAttackFailed = TTRUE;
            return TFALSE;
        }
        break;
    case AAIMoveProbe::PROBERESULT_Clear:
        break;
    }
    m_vJump = vDirection * GetJumpSpeed();
    m_fJumpTime = fDistance / GetJumpSpeed();
    LaunchJump(a_bNoMotor);
    ResetBadJumps();
    return TTRUE;
}

TBOOL AEnemy::UpdateJump(TFLOAT a_fDeltaTime)
{
    if (!HasEnemyFlag(ENEMYFLAG_NoMotorJump)) {
        CheckAttackCollision();
        m_fJumpTime -= a_fDeltaTime;
        if (m_fJumpTime <= 0.0f) {
            m_fJumpTime = 0.0f;
            return TFALSE;
        }
    }
    return TTRUE;
}

void AEnemy::LaunchJump(TBOOL a_bNoMotor)
{
    SetEnemyFlag(ENEMYFLAG_NoMotorJump, a_bNoMotor);
    if (!HasEnemyFlag(ENEMYFLAG_NoMotorJump))
        GetMotor()->Launch(m_vJump, m_fJumpTime, 0.0f, TTRUE);
}

void AEnemy::ResetCollisionFlags() { GetPathfinding()->m_iCollisionFlags = 0; }

void AEnemy::StartStatesForTask(TINT a_eTask)
{
    switch (a_eTask) {
    case BASETASK_AttackWait:
        InitWaitState();
        break;
    case AEnemySchedule::ENEMYTASK_GotoScout:
    case AEnemySchedule::ENEMYTASK_ChargeWayPoints:
        InitMoveState();
        break;
    case AEnemySchedule::ENEMYTASK_Taunt:
        InitChooseAttackState();
        break;
    case AEnemySchedule::ENEMYTASK_Appear:
        InitAppearState();
        break;
    case AEnemySchedule::ENEMYTASK_Stunned:
        InitStunState();
        break;
    case AEnemySchedule::ENEMYTASK_Fall:
        InitFallState();
        break;
    }
    ACharEntity::StartStatesForTask(a_eTask);
}

TBOOL AEnemy::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case BASETASK_AttackWait:
        return UpdateWaitState(a_fDeltaTime);
    case AEnemySchedule::ENEMYTASK_GotoScout:
    case AEnemySchedule::ENEMYTASK_ChargeWayPoints:
        return UpdateMoveState(a_fDeltaTime);
    case AEnemySchedule::ENEMYTASK_Taunt:
        return UpdateChooseAttackState(a_fDeltaTime);
    case AEnemySchedule::ENEMYTASK_Appear:
        return UpdateAppearState(a_fDeltaTime);
    case AEnemySchedule::ENEMYTASK_Hidden:
        return TFALSE;
    case AEnemySchedule::ENEMYTASK_Stunned:
        return UpdateStunState(a_fDeltaTime);
    case AEnemySchedule::ENEMYTASK_Fall:
        return UpdateFallState(a_fDeltaTime);
    default:
        return ACharEntity::UpdateCurrentStateTask(a_fDeltaTime);
    }
}

void AEnemy::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (IsDead())
        return;
    switch (a_rcPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_Kill:
        m_iHealth = 0;
        break;
    case AEntityIOPacket::MESSAGE_PropAttack: {
        if (IsInvulnerable())
            return;
        if (GetSchedule()->GetActiveSchedule() == BASESCHEDULE_Recoil)
            return;
        AAttackMessage *pAttack = (AAttackMessage *)a_rcPacket.m_pData;
        if (!pAttack->m_vDirection.IsNormalised(0.05f)) {
            pAttack->m_vDirection = GetPosition() - pAttack->m_vPosition;
            pAttack->m_vDirection.NormaliseXZ();
        }
        TakeDamage(pAttack->m_iDamage * AStaticCVars::cvEnemyTakeDamageMultiplier.GetInt());
        break;
    }
    case AEntityIOPacket::MESSAGE_PlayerAttack: {
        if (IsInvulnerable())
            return;
        AAttackMessage *pAttack = (AAttackMessage *)a_rcPacket.m_pData;
        if (!pAttack->m_vDirection.IsNormalised(0.05f)) {
            pAttack->m_vDirection = GetPosition() - pAttack->m_vPosition;
            pAttack->m_vDirection.NormaliseXZ();
        }
        if (((ACharEntity *)a_pCaller)->m_bHuman)
            TakeDamage(pAttack->m_iDamage * AStaticCVars::cvEnemyTakeDamageMultiplier.GetInt());
        APlayer *pEntry = TNULL;
        if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack && ((ACharEntity *)a_pCaller)->m_bHuman == TTRUE) {
            pEntry = ((APlayerEntity *)a_pCaller)->m_pEntry;
            pEntry->AddHitEnergy();
        }
        if (IsDead() && pEntry)
            pEntry->AddKillEnergy();
        break;
    }
    }
    if (IsDead())
        OnDeath(a_rcPacket);
    ACharEntity::HandleEntityIO(a_pCaller, a_rcPacket);
}

void AEnemy::ForgetEnemy(ABaseEntity *a_pEntity)
{
    if (a_pEntity == GetBehaviour()->GetSelectedEnemy())
        GetBehaviour()->SetSelectedEnemy(TNULL);
}

void AEnemy::OnDeath(const AEntityIOPacket &a_rcPacket)
{
    m_iCollisionMask = CollisionMask_Phased;
    GetCollisionObject()->m_iGroups = CollisionMask_Fallen;
    AAttackMessage *pAttack = (AAttackMessage *)a_rcPacket.m_pData;
    if (pAttack) {
        SetRecoil(RECOIL_BlownUp, pAttack->m_vDirection);
        SpawnPickups();
    }
}

TBOOL AEnemy::CanHit(ABaseEntity *a_pEntity) { return !a_pEntity->IsFlagged(AEntityFlags::FLAG_Enemy); }

TBOOL AEnemy::IsRecoilState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Recoil1:
    case STATE_Recoil2:
    case STATE_Recoil3:
    case STATE_KnockUp:
    case STATE_KnockDown:
    case STATE_KnockLand:
    case STATE_KnockGetUp:
    case STATE_BlownUp:
    case STATE_BlownDown:
    case STATE_BlownLand:
    case STATE_BlownGetUp:
    case STATE_Die:
    case STATE_Dead:
        return TTRUE;
    default:
        return TFALSE;
    }
}

TINT AEnemy::HandleFallenThroughWorld()
{
    ReleaseToWrapper();
    return TTRUE;
}

void AEnemy::SpawnPickups()
{
    for (TINT i = 0; i < m_iNumPickups; i++) {
        TVector4 vVelocity = RandomVelocity(2, 4.0f, 10.0f, 4);
        APickup *pPickup = APickupData::ms_pSingleton->GetPickup(m_iPickupType);
        if (pPickup) {
            pPickup->SetPosition(GetPosition());
            pPickup->SetMatrix(m_oMatrix);
            pPickup->Drop(this, vVelocity);
            pPickup->SetVisible(TTRUE);
            if (pPickup->IsA(&APickupSolid::ms_oClass))
                ((APickupSolid *)pPickup)->StartDying();
        }
    }
}

void AEnemy::SetTimeRatio(TFLOAT a_fTime, TFLOAT a_fMaxTime)
{
    if (a_fMaxTime > 0.0f) {
        TFLOAT fRatio;
        if (a_fTime >= a_fMaxTime)
            fRatio = 1.0f;
        else
            fRatio = a_fTime / a_fMaxTime;
        SetAlpha(1.0f - fRatio);
    }
}

void AEnemy::SetAlpha(TFLOAT a_fAlpha)
{
    SetShadowHidden(a_fAlpha == 0.0f);
    GetModelComponent()->m_pModelInstance->m_pSceneObject->SetOpacity(a_fAlpha);
}

void AEnemy::InitIdleState() { SetState(STATE_Idle); }

TBOOL AEnemy::UpdateIdleState(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TFALSE;
    if (m_iEntityState != STATE_Idle)
        bResult = TTRUE;
    ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
    return bResult;
}

void AEnemy::InitWaitState() { SetState(STATE_Idle); }

TBOOL AEnemy::UpdateWaitState(TFLOAT a_fDeltaTime)
{
    if (m_iEntityState == STATE_Idle)
        return TFALSE;
    return TTRUE;
}

void AEnemy::InitFidgetState() { SetState(STATE_Fidget); }

TBOOL AEnemy::UpdateFidgetState(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TFALSE;
    switch (m_iEntityState) {
    case STATE_Fidget:
        if (HasPoseFinished())
            SetState(STATE_Idle);
        break;
    default:
        bResult = TTRUE;
        break;
    }
    return bResult;
}

void AEnemy::InitMoveState()
{
    TINT iState = STATE_Walk;
    if (GetBehaviour()->GetSelectedEnemy() || GetSchedule()->GetActiveSchedule() == AEnemySchedule::ENEMYSCHEDULE_ChargeWayPoints)
        iState = STATE_Run;
    SetState(iState);
}

void AEnemy::UpdateFacing(TFLOAT a_fDeltaTime)
{
    TVector4 vFacing = GetDesiredFacing();
    TurnToFace(a_fDeltaTime, vFacing, *GetTurnSettings());
    UpdateTurnState(a_fDeltaTime);
}

void AEnemy::InitDeathState()
{
    if (m_iRecoil == RECOIL_Unset || m_iRecoil == RECOIL_None)
        SetState(STATE_Dead);
    else
        ApplyRecoil(m_iRecoil, m_vRecoilDirection);
}

TBOOL AEnemy::UpdateDeathState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_BlownUp:
        if (HasStateTimedOut() || GetMotor()->m_vVelocity.y > -g_fEpsilon)
            SetState(STATE_BlownDown);
        break;
    case STATE_BlownDown:
        if (GetMotor()->IsOnGround(0.03f)) {
            GetMotor()->SetVelocity(TVector4::VEC_ZERO);
            SetState(STATE_Dead);
        }
        break;
    case STATE_Die:
        if (GetMotor()->IsEnabled() && GetMotor()->IsOnGround(g_fOnGroundTime)) {
            GetMotor()->m_bEnabled = TFALSE;
            SetHash(TFALSE);
        }
        return HasStateTimedOut();
    case STATE_Dead:
        if (GetMotor()->IsEnabled() && GetMotor()->IsOnGround(g_fOnGroundTime)) {
            GetMotor()->m_bEnabled = TFALSE;
            SetHash(TFALSE);
        }
        SetTimeRatio(m_fStateTime, GetStateComponent()->GetStateLength(m_iEntityState));
        return HasStateTimedOut();
    default:
        return TTRUE;
    }
    return TFALSE;
}

void AEnemy::UpdateFallTime(TFLOAT a_fDeltaTime)
{
    if (GetMotor()->m_iState != 2 && GetMotor()->m_iState != 1 && GetMotor()->m_vVelocity.y >= 2.5f) {
        m_fFallTime += a_fDeltaTime;
        if (m_fFallTime > 0.35f && CanPlayFallSchedule())
            GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Fall);
    } else {
        m_fFallTime = 0.0f;
    }
}

void AEnemy::InitFallState() { SetState(STATE_Fall); }

TBOOL AEnemy::UpdateFallState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_Fall:
        if (GetMotor()->IsOnGround(g_fOnGroundTime))
            SetState(STATE_FallLand);
        return TFALSE;
    case STATE_FallLand:
        return HasStateFinished();
    default:
        return TTRUE;
    }
}

TBOOL AEnemy::CanPlayFallSchedule() { return GetSchedule()->GetActiveSchedule() != AEnemySchedule::ENEMYSCHEDULE_Fall; }

TVector4 AEnemy::GetScaledHalfSize()
{
    TVector4 vHalfSize = GetCollisionObject()->GetHalfSize();
    vHalfSize.x *= GetWidthScale();
    vHalfSize.z *= GetWidthScale();
    return vHalfSize;
}

TFLOAT AEnemy::GetFleeRange() { return AEnemyManager::ms_pSingleton->m_pData->m_fFleeRange; }
TFLOAT AEnemy::GetWidthScale() { return AEnemyManager::ms_pSingleton->m_pData->m_fWidthScale; }
TFLOAT AEnemy::GetFidgetFreq() { return AEnemyManager::ms_pSingleton->m_pData->m_fFidgetFreq; }

void AEnemy::SetBBox(TVector4 a_vHalfSize)
{
    ACharEntity::SetBBox(a_vHalfSize);
    GetCollisionObject()->SetHalfSize(a_vHalfSize);
}

void AEnemy::SetPath(AWaypointDataPath *a_pPath, TINT a_iPoint)
{
    m_bPathLoops = TFALSE;
    m_pPath = a_pPath;
    m_iPathStart = a_iPoint;
    m_iPathPoint = a_iPoint;
    if (a_pPath) {
        AWaypointDataPoint &rPoint = a_pPath->GetPoint(a_iPoint);
        for (TINT i = 0; i < rPoint.m_iNumNext; i++) {
            if (rPoint.m_pNext[i].m_iPoint == 0) {
                m_bPathLoops = TTRUE;
                break;
            }
        }
    }
}

TVector4 AEnemy::GetPathPoint()
{
    if (m_pPath && m_iPathPoint >= 0) {
        TVector4 vPoint = m_pPath->GetPoint(m_iPathPoint).m_pNode->m_vPosition;
        return vPoint;
    }
    return TVector4::VEC_ZERO;
}

void AEnemy::NextPathPoint()
{
    if (m_pPath == TNULL)
        return;
    if (--m_iPathPoint >= 0)
        return;
    if (m_bPathLoops)
        m_iPathPoint = m_iPathStart;
    else
        m_iPathPoint = -1;
}

TBOOL AEnemy::IsAtLastPathPoint()
{
    return m_bPathLoops == TTRUE ? TFALSE : m_iPathPoint == 0;
}

TBOOL AEnemy::IsBlownUp()
{
    TBOOL bResult = TFALSE;
    if (!GetMotor()->IsOnGround(g_fOnGroundTime) && (GetState() == STATE_BlownUp || GetState() == STATE_BlownDown))
        bResult = TTRUE;
    return bResult;
}

void AEnemy::SetTrigger(APropTriggerEnemyGroup *a_pTrigger) { m_pTrigger = a_pTrigger; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AEnemy_Stripped()
{
    return -1.0f;
}

// The inline virtual functions, in the original's order.
inline TBOOL AEnemy::IsInvulnerable() { return TFALSE; }
inline TINT AEnemy::IsTargetable() { return 1; }
inline TINT AEnemy::GetTargettingPriority() { return PRIORITY_Normal; }
inline void AEnemy::OnAttackTimedOut(ABaseEntity *a_pTarget) {}
inline TINT AEnemy::GetMaxTasks() { return 0; }
inline TFLOAT AEnemy::GetLeaderRange() { return 0.0f; }
inline void AEnemy::TakeDamage(TINT a_iDamage) { m_iHealth -= a_iDamage; }
inline TBOOL AEnemy::IsStunned() { return TFALSE; }
inline TBOOL AEnemy::CanChangeEnemy() { return TTRUE; }
inline TBOOL AEnemy::UpdateMoveState(TFLOAT a_fDeltaTime) { return TFALSE; }
inline void AEnemy::InitChooseAttackState() {}
inline TBOOL AEnemy::UpdateChooseAttackState(TFLOAT a_fDeltaTime) { return TTRUE; }
inline void AEnemy::InitAppearState() {}
inline TBOOL AEnemy::UpdateAppearState(TFLOAT a_fDeltaTime) { return TTRUE; }
inline void AEnemy::InitStunState() {}
inline TBOOL AEnemy::UpdateStunState(TFLOAT a_fDeltaTime) { return TTRUE; }
inline void AEnemy::UpdateTurnState(TFLOAT a_fDeltaTime) {}
inline TFLOAT AEnemy::GetJumpSpeed() { return 0.0f; }
inline TFLOAT AEnemy::GetJumpMin() { return 0.0f; }
inline TFLOAT AEnemy::GetJumpMax() { return 0.0f; }
inline TFLOAT AEnemy::GetJumpExtra() { return 0.0f; }
inline TBOOL AEnemy::Unk112(ABaseEntity *a_pEntity) { return TFALSE; }
inline void AEnemy::CheckAttackCollision() {}
inline TBOOL AEnemy::CanJumpAnyway(TVector4 &a_rvGoal, TINT a_iResult) { return TFALSE; }
inline void AEnemy::ResetBadJumps() {}
