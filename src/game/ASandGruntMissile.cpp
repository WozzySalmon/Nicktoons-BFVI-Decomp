// Unit 0x7F0DBA30-0x7F0DC700: ASandGruntMissile.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AProjectileManager.h"
#include "game/ARandom.h"
#include "game/ASandGruntMissile.h"
#include "game/ASandGruntMissileBehaviour.h"
#include "game/AModelProjectile.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"

TDEFINE_CLASS(ASandGruntMissile, ASandGrunt, 0x10000, 16);

ASandGruntMissile::ASandGruntMissile()
    : m_iHandNode(-1), m_pProjectile(TNULL)
{
}

ASandGruntMissile::~ASandGruntMissile() {}

void ASandGruntMissile::Create()
{
    AEnemy::Create();
    m_iHandNode = GetModelComponent()->m_pModelInstance->GetNode("Locator_Ball");
}

void ASandGruntMissile::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

void ASandGruntMissile::CreateBehaviour() { m_pBehaviour = new ASandGruntMissileBehaviour(this); }

void ASandGruntMissile::CreateSchedule() { m_pSchedule = new ASandGruntMissileSchedule(this); }

inline void ASandGruntMissile::RemoveProjectile()
{
    if (m_pProjectile) {
        m_pProjectile->Stop();
        m_pProjectile = TNULL;
    }
}

void ASandGruntMissile::OnDeath(const AEntityIOPacket &a_rcPacket)
{
    RemoveProjectile();
    AEnemy::OnDeath(a_rcPacket);
}

void ASandGruntMissile::Tick(TFLOAT a_fDeltaTime)
{
    ASandGrunt::Tick(a_fDeltaTime);
    UpdateProjectile();
}

void ASandGruntMissile::UpdateProjectile()
{
    if (m_pProjectile) {
        TVector4 vPosition;
        if ((GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High) {
            TMatrix44 oMatrix;
            GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iHandNode, &oMatrix);
            vPosition = oMatrix.GetTranslation();
        } else {
            vPosition = GetPosition();
        }
        m_pProjectile->SetPosition(vPosition);
        m_pProjectile->Tick(0.0f);
    }
}

void ASandGruntMissile::OnLODChanging(TINT a_iLOD)
{
    if ((GetFlags() & AEntityFlags::LOD_Mask) != a_iLOD && a_iLOD == AEntityFlags::LOD_Low)
        RemoveProjectile();
    AEnemy::OnLODChanging(a_iLOD);
}

void ASandGruntMissile::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Attack:
        ThrowProjectile();
        break;
    case STATE_Reload:
        m_pProjectile = (AModelProjectile *)AProjectileManager::GetSingleton()->CreateProjectile(GetProjectileType());
        if (m_pProjectile) {
            UpdateProjectile();
            m_pProjectile->SetModelVisible(TTRUE);
            m_pProjectile->m_uiProjectileFlags &= ~1;
            m_pProjectile->m_uiProjectileFlags &= ~2;
            m_pProjectile->Activate(this);
        }
        break;
    default:
        ASandGrunt::OnEnterState(a_iState);
        break;
    }
}

void ASandGruntMissile::StartStatesForTask(TINT a_eTask)
{
    if (a_eTask == ASandGruntMissileSchedule::TASK_Reload)
        InitReloadState();
    ASandGrunt::StartStatesForTask(a_eTask);
}

TBOOL ASandGruntMissile::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case ASandGruntMissileSchedule::TASK_Reload:
        return UpdateReloadState(a_fDeltaTime);
    default:
        return ASandGrunt::UpdateCurrentStateTask(a_fDeltaTime);
    }
}

void ASandGruntMissile::InitIdleState()
{
    m_fFidgetTimer = 0.2f;
    AEnemy::InitIdleState();
}

TBOOL ASandGruntMissile::UpdateIdleState(TFLOAT a_fDeltaTime)
{
    if (m_iEntityState == STATE_Idle) {
        m_fFidgetTimer -= a_fDeltaTime;
        if (m_fFidgetTimer <= 0.0f) {
            if (m_pProjectile) {
                TINT iState;
                if (ARandom::GetSingleton()->m_oRandom.GetInt(1) == 0)
                    iState = STATE_Fidget;
                else
                    iState = STATE_Fidget2;
                SetState(iState);
            }
        }
    } else if (HasStateTimedOut()) {
        m_fFidgetTimer = 0.2f;
        SetState(STATE_Idle);
    }
    return TFALSE;
}

void ASandGruntMissile::InitAttackState() { SetState(STATE_AttackStart); }

TBOOL ASandGruntMissile::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    if (!m_pProjectile)
        return TTRUE;
    TBOOL bResult = TFALSE;
    switch (m_iEntityState) {
    case STATE_AttackStart:
        ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        break;
    case STATE_Attack:
        bResult = HasStateTimedOut();
        break;
    default:
        bResult = TTRUE;
        break;
    }
    return bResult;
}

void ASandGruntMissile::InitRecoilState()
{
    RemoveProjectile();
    ACharEntity::InitRecoilState();
}

void ASandGruntMissile::InitReloadState() { SetState(STATE_ReloadStart); }

TBOOL ASandGruntMissile::UpdateReloadState(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TFALSE;
    switch (m_iEntityState) {
    case STATE_ReloadStart:
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        break;
    case STATE_Reload:
        bResult = HasStateTimedOut();
        break;
    default:
        bResult = TTRUE;
        break;
    }
    return bResult;
}

void ASandGruntMissile::ThrowProjectile()
{
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iHandNode, &oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation();
    TVector4 vTarget = ((AEnemyBehaviour *)GetBehaviour())->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL);
    TVector4 vDirection = vTarget - vPosition;
    vDirection.NormaliseXZ();
    TFLOAT fTime = TVector4::Distance(vTarget, vPosition) / GetData()->m_fProjectileSpeed;
    TVector4 vGravity(0.0f, 9.8f, 0.0f);
    TVector4 vVelocity = vDirection;
    TFLOAT fDrop = fTime * 0.5f * fTime * vGravity.y;
    vVelocity.Multiply(GetData()->m_fProjectileSpeed);
    vVelocity.y = vTarget.y - vPosition.y - fDrop / fTime;
    vVelocity.w = 1.0f;
    m_pProjectile->SetPosition(vPosition);
    m_pProjectile->SetVelocity(vVelocity);
    m_pProjectile->SetAcceleration(vGravity);
    m_pProjectile->m_uiProjectileFlags |= 1;
    m_pProjectile->m_uiProjectileFlags |= 2;
    SetupProjectile();
    m_pProjectile = TNULL;
}

void ASandGruntMissile::SetupProjectile()
{
    m_pProjectile->m_iDamage = GetData()->m_iAttackDamage;
    m_pProjectile->m_iAttackType = AAttackMessage::ATTACK_SandGruntMissile;
    m_pProjectile->m_iRecoil = GetData()->m_iAttackRecoil;
    m_pProjectile->m_fRadius = 1.0f;
}

const TCHAR *ASandGruntMissile::GetModelName() { return GetData()->m_szModelName; }
TINT ASandGruntMissile::GetMaxLife() { return GetData()->m_iMaxLife; }
TFLOAT ASandGruntMissile::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }
TFLOAT ASandGruntMissile::GetRunSpeed() { return GetData()->m_fRunSpeed; }
TFLOAT ASandGruntMissile::GetVisualRange() { return GetData()->m_fVisualRange; }
TINT ASandGruntMissile::GetMaxTasks() { return GetData()->m_iMaxTasks; }
TFLOAT ASandGruntMissile::GetWidthScale() { return GetData()->m_fWidthScale; }
TFLOAT ASandGruntMissile::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }
TINT ASandGruntMissile::GetProjectileType() { return PROJECTILETYPE_SandGruntBall; }
TFLOAT ASandGruntMissile::GetLeaderRange() { return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandGruntMissile_Stripped()
{
    return -1.0f;
}

inline TINT ASandGruntMissile::GetSquad() { return 1; }
