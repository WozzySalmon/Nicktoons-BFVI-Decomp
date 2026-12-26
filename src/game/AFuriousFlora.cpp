// Unit 0x7F0E23D4-0x7F0E31D0: AFuriousFlora.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityModelComponent.h"
#include "game/AFuriousFlora.h"
#include "game/AFuriousFloraBehaviour.h"
#include "game/AModelInstance.h"
#include "game/AProjectileManager.h"
#include "game/AProjectileSeedPod.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"

TDEFINE_CLASS(AFuriousFlora, AEnemy, 0x10000, 16);

AFuriousFlora::AFuriousFlora()
    : m_iHandNode(-1), m_pProjectile(TNULL)
{
    m_uiEnemyFlags |= ENEMYFLAG_NoHitEffects;
}

AFuriousFlora::~AFuriousFlora() {}

void AFuriousFlora::Create()
{
    AEnemy::Create();
    m_iHandNode = GetModelComponent()->m_pModelInstance->GetNode("ch_locatorlhand");
}

void AFuriousFlora::CreateBehaviour() { m_pBehaviour = new AFuriousFloraBehaviour(this); }

void AFuriousFlora::CreateSchedule() { m_pSchedule = new AFuriousFloraSchedule(this); }

const TCHAR *AFuriousFlora::GetModelName() { return GetData()->m_szModelName; }

TINT AFuriousFlora::GetMaxLife() { return GetData()->m_iMaxLife; }

void AFuriousFlora::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

TFLOAT AFuriousFlora::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }

TFLOAT AFuriousFlora::GetRunSpeed() { return GetData()->m_fRunSpeed; }

TFLOAT AFuriousFlora::GetVisualRange() { return GetData()->m_fVisualRange; }

TINT AFuriousFlora::GetMaxTasks() { return GetData()->m_iMaxTasks; }

TFLOAT AFuriousFlora::GetWidthScale() { return GetData()->m_fWidthScale; }

TFLOAT AFuriousFlora::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }

TFLOAT AFuriousFlora::GetSeedPodRadius() { return GetData()->m_fSeedPodRadius; }

void AFuriousFlora::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Bite:
        HitMelee();
        break;
    case STATE_Spit:
        ThrowProjectile();
        break;
    case STATE_SpitLoad:
        m_pProjectile = (AProjectileSeedPod *)AProjectileManager::GetSingleton()->CreateProjectile(GetProjectileType());
        if (m_pProjectile) {
            UpdateProjectile();
            m_pProjectile->m_uiProjectileFlags &= ~1;
            m_pProjectile->m_uiProjectileFlags &= ~2;
            m_pProjectile->Activate(this);
        }
        break;
    default:
        AEnemy::OnEnterState(a_iState);
        break;
    }
}

void AFuriousFlora::InitAttackState()
{
    switch (GetBehaviour()->GetCurrentAttackType()) {
    case AFuriousFloraBehaviour::ATTACKTYPE_Bite:
        SetState(STATE_BiteStart);
        break;
    case AFuriousFloraBehaviour::ATTACKTYPE_Spit:
        SetState(STATE_SpitStart);
        break;
    default:
        SetState(STATE_BiteStart);
        break;
    }
}

TBOOL AFuriousFlora::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_BiteStart:
    case STATE_SpitStart:
        ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    case STATE_SpitLoad:
        if (!m_pProjectile)
            return TTRUE;
        // fall through
    case STATE_Bite:
    case STATE_Spit:
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    default:
        return HasStateTimedOut();
    }
}

void AFuriousFlora::InitIdleState()
{
    m_fFidgetTimer = 0.75f;
    AEnemy::InitIdleState();
}

TBOOL AFuriousFlora::UpdateIdleState(TFLOAT a_fDeltaTime)
{
    if (m_iEntityState == STATE_Idle) {
        ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
        m_fFidgetTimer -= a_fDeltaTime;
        if (m_fFidgetTimer <= 0.0f) {
            if (!m_pProjectile)
                SetState(STATE_Fidget);
        }
    } else if (HasStateTimedOut()) {
        m_fFidgetTimer = 0.75f;
        SetState(STATE_Idle);
    }
    return TFALSE;
}

void AFuriousFlora::InitDeathState() { SetState(16); }

inline void AFuriousFlora::RemoveProjectile()
{
    if (m_pProjectile) {
        m_pProjectile->Deactivate(0);
        m_pProjectile = TNULL;
    }
}

void AFuriousFlora::OnRecoil(TINT a_iRecoil)
{
    RemoveProjectile();
    AEnemy::OnRecoil(a_iRecoil);
}

void AFuriousFlora::OnLODChanging(TINT a_iLOD)
{
    if ((GetFlags() & AEntityFlags::LOD_Mask) != a_iLOD && a_iLOD == AEntityFlags::LOD_Low)
        RemoveProjectile();
    AEnemy::OnLODChanging(a_iLOD);
}

void AFuriousFlora::OnDeath(const AEntityIOPacket &a_rcPacket)
{
    RemoveProjectile();
    AEnemy::OnDeath(a_rcPacket);
}

void AFuriousFlora::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    UpdateProjectile();
}

void AFuriousFlora::HitMelee()
{
    CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_FuriousFloraMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRange0Max, GetHalfSize().y, 0.0f,
                        GetData()->m_iAttackDamage, GetData()->m_iAttackRecoil);
}

void AFuriousFlora::ThrowProjectile()
{
    if (m_pProjectile) {
        TMatrix44 oMatrix;
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iHandNode, &oMatrix);
        TVector4 vPosition = oMatrix.GetTranslation();
        TVector4 vTarget = ((AEnemyBehaviour *)GetBehaviour())->GetEnemyPredictedPosition(TNULL, 1.5f, TNULL);
        if (GetBehaviour()->GetSelectedEnemy()) {
            TVector4 vDirection = vPosition - vTarget;
            vDirection.NormaliseXZ();
            vDirection.Multiply(GetBehaviour()->GetSelectedEnemy()->m_fEntityRadius);
            vTarget += vDirection;
        }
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
        m_pProjectile->m_fBurstRadius = GetSeedPodRadius();
        m_pProjectile->m_iDamage = GetData()->m_iProjectileDamage;
        m_pProjectile->m_iAttackType = AAttackMessage::ATTACK_SeedPod;
        m_pProjectile->m_iRecoil = GetData()->m_iProjectileRecoil;
        m_pProjectile->m_fBurstRadius = GetData()->m_fSeedPodRadius;
        m_pProjectile->m_fRadius = GetData()->m_fProjectileRadius;
        m_pProjectile = TNULL;
    }
}

void AFuriousFlora::UpdateProjectile()
{
    if (m_pProjectile) {
        TMatrix44 oMatrix;
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iHandNode, &oMatrix);
        TVector4 vPosition = oMatrix.GetTranslation();
        m_pProjectile->SetPosition(vPosition);
        m_pProjectile->Tick(0.0f);
    }
}

TFLOAT AFuriousFlora::GetLeaderRange() { return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AFuriousFlora_Stripped()
{
    return -1.0f;
}

inline TINT AFuriousFlora::GetSquad() { return 10; }
inline TINT AFuriousFlora::GetProjectileType() { return 11; }
