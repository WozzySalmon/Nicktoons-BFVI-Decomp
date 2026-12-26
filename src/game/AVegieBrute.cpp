// Unit 0x7F0FB9F4-0x7F0FC3DC: AVegieBrute.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AProjectileManager.h"
#include "game/AProjectileSeedPod.h"
#include "game/AVegieBrute.h"
#include "game/AVegieBruteBehaviour.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"

TDEFINE_CLASS(AVegieBrute, AFuriousFlora, 0x10000, 16);

AVegieBrute::AVegieBrute() {}

AVegieBrute::~AVegieBrute() {}

void AVegieBrute::Create()
{
    AFuriousFlora::Create();
    m_iHandNode = GetModelComponent()->m_pModelInstance->GetNode("ch_LocatorRHand");
}

void AVegieBrute::OnDataLoad()
{
    AFuriousFlora::OnDataLoad();
    SetBBox(*GetData()->m_pvHalfSize);
}

void AVegieBrute::CreateBehaviour() { m_pBehaviour = new AVegieBruteBehaviour(this); }

void AVegieBrute::CreateSchedule() { m_pSchedule = new AVegieBruteSchedule(this); }

void AVegieBrute::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Counter:
        GetBehaviour()->SetCurrentAttackType(AVegieBruteBehaviour::ATTACKTYPE_Counter);
        HitCounter();
        break;
    default:
        AFuriousFlora::OnEnterState(a_iState);
        break;
    }
}

void AVegieBrute::StartStatesForTask(TINT a_eTask)
{
    if (a_eTask == AVegieBruteSchedule::TASK_BlockCounter)
        InitCounterState();
    AEnemy::StartStatesForTask(a_eTask);
}

TBOOL AVegieBrute::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case AVegieBruteSchedule::TASK_BlockCounter:
        return UpdateCounterState(a_fDeltaTime);
    default:
        return AEnemy::UpdateCurrentStateTask(a_fDeltaTime);
    }
}

void AVegieBrute::InitCounterState() { SetState(STATE_CounterStart); }

TBOOL AVegieBrute::UpdateCounterState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_CounterStart:
    case STATE_Counter:
        if (HasStateFinished())
            SetState(m_iEntityState + 1);
        break;
    case STATE_CounterEnd:
        return HasStateFinished();
    default:
        return TTRUE;
    }
    return TFALSE;
}

void AVegieBrute::InitBlockState() { SetState(26); }

TBOOL AVegieBrute::UpdateBlockState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_BlockStart:
    case STATE_Block:
        if (HasStateFinished())
            SetState(m_iEntityState + 1);
        break;
    case STATE_BlockEnd:
        return HasStateFinished();
    default:
        return TTRUE;
    }
    return TFALSE;
}

void AVegieBrute::HitCounter()
{
    CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_VegieBruteCounter, GetData()->m_fCounterMinDot, GetData()->m_fCounterRange, GetHalfSize().y, 0.0f,
                        GetData()->m_iCounterDamage, GetData()->m_iCounterRecoil);
}

void AVegieBrute::HitMelee()
{
    CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_VegieBruteMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRange0Max, GetHalfSize().y, 0.0f,
                        GetData()->m_iAttackDamage, GetData()->m_iAttackRecoil);
}

void AVegieBrute::ThrowProjectile()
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
    m_pProjectile->m_fBurstRadius = GetSeedPodRadius();
    m_pProjectile->m_iDamage = GetData()->m_iProjectileDamage;
    m_pProjectile->m_iAttackType = AAttackMessage::ATTACK_VegieBruteSeedPod;
    m_pProjectile->m_iRecoil = GetData()->m_iProjectileRecoil;
    m_pProjectile->m_fBurstRadius = GetData()->m_fSeedPodRadius;
    m_pProjectile->m_fRadius = GetData()->m_fProjectileRadius;
    m_pProjectile = TNULL;
}

TBOOL AVegieBrute::IsInvulnerable()
{
    return GetState() <= STATE_CounterEnd && GetState() >= STATE_BlockStart;
}

const TCHAR *AVegieBrute::GetModelName() { return GetData()->m_szModelName; }

TINT AVegieBrute::GetMaxLife() { return GetData()->m_iMaxLife; }

TFLOAT AVegieBrute::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }

TFLOAT AVegieBrute::GetRunSpeed() { return GetData()->m_fRunSpeed; }

TFLOAT AVegieBrute::GetVisualRange() { return GetData()->m_fVisualRange; }

TINT AVegieBrute::GetMaxTasks() { return GetData()->m_iMaxTasks; }

TFLOAT AVegieBrute::GetWidthScale() { return GetData()->m_fWidthScale; }

TFLOAT AVegieBrute::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }

TFLOAT AVegieBrute::GetSeedPodRadius() { return GetData()->m_fSeedPodRadius; }

TFLOAT AVegieBrute::GetLeaderRange()
{
    return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AVegieBrute_Stripped()
{
    return -1.0f;
}

inline TINT AVegieBrute::GetSquad() { return 23; }

inline TINT AVegieBrute::GetProjectileType() { return 20; }
