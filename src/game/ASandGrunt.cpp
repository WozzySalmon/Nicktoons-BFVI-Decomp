// Unit 0x7F0D9C64-0x7F0DA858: ASandGrunt.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AEntityComponents.h"
#include "game/ASandGrunt.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/AEnemyManager.h"
#include "game/AEnemySchedule.h"
#include "game/ASandGruntBehaviour.h"
#include "game/ACollisionMasks.h"

TDEFINE_CLASS_NORUNTIME(ASandGrunt, AEnemy, 0x10000, 1);

ASandGrunt::ASandGrunt()
{
    m_bHidden = TFALSE;
    m_fUnused1F0 = 0.0f;
    m_vTeleport = TVector4::VEC_ZERO;
    m_iUnused210 = 1;
    m_fTeleportTime = 0.0f;
    m_uiEnemyFlags |= ENEMYFLAG_NoHitEffects;
}

ASandGrunt::~ASandGrunt() {}

void ASandGrunt::SetActive(TBOOL a_bActive, TBOOL a_bHidden)
{
    AEnemy::SetActive(a_bActive, TFALSE);
    m_fTeleportTime = 0.0f;
    if (a_bActive) {
        if (a_bHidden) {
            m_bHidden = TTRUE;
            GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Hidden);
        } else {
            GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Spawn);
        }
    }
}

void ASandGrunt::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fTeleportTime > 0.0f)
        m_fTeleportTime -= a_fDeltaTime;
    AEnemy::Tick(a_fDeltaTime);
}

TBOOL ASandGrunt::IsInvulnerable()
{
    switch (m_iEntityState) {
    case STATE_Die:
    case STATE_Dead:
    case STATE_Appear:
    case STATE_TeleportOut:
        return TTRUE;
    default:
        return TFALSE;
    }
}

void ASandGrunt::StartStatesForTask(TINT a_eTask)
{
    switch (a_eTask) {
    case AEnemySchedule::ENEMYTASK_Hidden:
        InitHiddenState();
        break;
    case ASandGruntSchedule::TASK_Teleport:
        InitTeleportState();
        break;
    }
    AEnemy::StartStatesForTask(a_eTask);
}

TBOOL ASandGrunt::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case AEnemySchedule::ENEMYTASK_Hidden:
        return UpdateHiddenState(a_fDeltaTime);
    case ASandGruntSchedule::TASK_Teleport:
        return UpdateTeleportState(a_fDeltaTime);
    default:
        return AEnemy::UpdateCurrentStateTask(a_fDeltaTime);
    }
}

void ASandGrunt::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Hidden:
        SetVisible(TFALSE);
        m_pCollision->m_iGroups = 0;
        break;
    case STATE_Appear:
        SetVisible(TTRUE);
        SetAlpha(0.0f);
        m_pCollision->m_iGroups = CollisionMask_Solid;
        break;
    case STATE_TeleportOut:
        SetAlpha(1.0f);
        GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        break;
    case STATE_TeleportIn:
        SetAlpha(0.0f);
        GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        if (m_vTeleport.IsEqual(TVector4::VEC_ZERO) != TTRUE)
            SetPosition(m_vTeleport);
        m_fTeleportTime = 3.0f;
        break;
    default:
        AEnemy::OnEnterState(a_iState);
        break;
    }
}

void ASandGrunt::OnLeaveState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_TeleportOut:
        SetAlpha(0.0f);
        GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        GetMotor()->m_uiFlags |= 0x40;
        break;
    case STATE_Appear:
    case STATE_TeleportIn:
        SetAlpha(1.0f);
        m_vTeleport = TVector4::VEC_ZERO;
        GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        GetMotor()->m_uiFlags |= 0x40;
        break;
    default:
        AEnemy::OnLeaveState(a_iState);
        break;
    }
}

void ASandGrunt::InitAppearState() { SetState(STATE_Appear); }

TBOOL ASandGrunt::UpdateAppearState(TFLOAT a_fDeltaTime)
{
    if (HasStateTimedOut())
        return TTRUE;
    TFLOAT fTime = GetStateTime(m_iEntityState);
    SetAlpha(m_fStateTime / fTime);
    return TFALSE;
}

void ASandGrunt::InitTeleportState() { SetState(STATE_TeleportOut); }

TBOOL ASandGrunt::UpdateTeleportState(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TFALSE;
    switch (m_iEntityState) {
    case STATE_TeleportOut: {
        if (HasStateTimedOut())
            SetState(STATE_TeleportIn);
        TFLOAT fTime = GetStateTime(m_iEntityState);
        SetAlpha(1.0f - m_fStateTime / fTime);
        break;
    }
    case STATE_TeleportIn:
        bResult = HasStateTimedOut();
        if (!bResult) {
            TFLOAT fTime;
            if (GetStateComponent()->GetStateLength(m_iEntityState) > 0.0f)
                fTime = GetStateComponent()->GetStateLength(m_iEntityState);
            else
                fTime = GetPoseController()->GetPoseLength(m_iEntityState);
            SetAlpha(m_fStateTime / fTime);
        }
        break;
    default:
        bResult = TTRUE;
        break;
    }
    return bResult;
}

TBOOL ASandGrunt::CanTeleport() { return TFALSE; }

TBOOL ASandGrunt::SetTeleport(const TVector4 &a_rcPosition)
{
    TVector4 vNormal;
    AEnemyManager::ms_pSingleton->m_bCanUpdate = TFALSE;
    TVector4 vPoint = a_rcPosition;
    TFLOAT fHeight = GetCollisionObject()->GetHalfSize().y;
    vPoint.y -= fHeight * 2.0f;
    if (GetBehaviour()->EntityGroundPosition(&vPoint, fHeight * 4.0f, GetCollisionObject(), 0) == TFALSE)
        return TFALSE;
    TVector4 vFrom = vPoint;
    vFrom.y -= fHeight;
    TFLOAT fDistance = 0.1f;
    TFLOAT fStep;
    if (ACollisionManager2::GetSingleton()->CollideSweptAABB(vFrom, GetCollisionObject()->GetHalfSize(), TVector4::VEC_POSY, fDistance, vNormal, 0.0f, fStep,
                                                  GetCollisionObject(), TNULL, 2, m_iCollisionMask, 0x27) != TNULL)
        return TFALSE;
    m_vTeleport = vPoint;
    return TTRUE;
}

void ASandGrunt::InitHiddenState() { SetState(STATE_Hidden); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandGrunt_Stripped()
{
    return -1.0f;
}

inline TBOOL ASandGrunt::UpdateHiddenState(TFLOAT a_fDeltaTime) { return TFALSE; }
