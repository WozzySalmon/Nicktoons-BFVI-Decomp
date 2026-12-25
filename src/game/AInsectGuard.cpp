// Unit 0x7F0E16A8-0x7F0E1DAC: AInsectGuard.
#include <new>
#include "game/AEntityModelComponent.h"
#include "game/AInsectGuard.h"
#include "game/AInsectGuardBehaviour.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"

TDEFINE_CLASS(AInsectGuard, AEnemy, 0x10000, 16);

AInsectGuard::AInsectGuard() {}

AInsectGuard::~AInsectGuard() {}

void AInsectGuard::CreateBehaviour() { m_pBehaviour = new AInsectGuardBehaviour(this); }

void AInsectGuard::CreateSchedule() { m_pSchedule = new AInsectGuardSchedule(this); }

void AInsectGuard::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackEnd:
        CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_InsectGuard, GetData()->m_fAttackMinDot, GetData()->m_fAttackRangeMax,
                            GetHalfSize().y * 2.0f, 0.0f, GetData()->m_iAttackRecoil, GetData()->m_iMeleeRecoil);
        SetShadowHidden(TTRUE);
        break;
    case STATE_Attack:
        SetShadowHidden(TTRUE);
        break;
    case STATE_Die:
    case STATE_Dead:
    default:
        AEnemy::OnEnterState(a_iState);
        break;
    }
}

void AInsectGuard::OnLeaveState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Die:
    case STATE_Dead:
        SetShadowHidden(TFALSE);
        break;
    case STATE_Attack:
    case STATE_AttackEnd:
        SetShadowHidden(TFALSE);
        return;
    default:
        break;
    }
    AEnemy::OnLeaveState(a_iState);
}

void AInsectGuard::StartStatesForTask(TINT a_eTask)
{
    if (a_eTask == AInsectGuardSchedule::TASK_WarnEnemy)
        InitWarnState();
    AEnemy::StartStatesForTask(a_eTask);
}

TBOOL AInsectGuard::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    if (m_eCurrentTask == AInsectGuardSchedule::TASK_WarnEnemy)
        return UpdateWarnState(a_fDeltaTime);
    else
        return AEnemy::UpdateCurrentStateTask(a_fDeltaTime);
}

void AInsectGuard::InitAttackState() { SetState(STATE_Attack); }

TBOOL AInsectGuard::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    if (m_iEntityState == STATE_Attack) {
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    }
    return HasStateTimedOut();
}

void AInsectGuard::InitFidgetState() { SetState(STATE_Fidget); }

TBOOL AInsectGuard::UpdateFidgetState(TFLOAT a_fDeltaTime)
{
    return HasStateFinished();
}

void AInsectGuard::InitWarnState() { SetState(STATE_Warn); }

TBOOL AInsectGuard::UpdateWarnState(TFLOAT a_fDeltaTime)
{
    return HasStateFinished();
}

void AInsectGuard::InitDeathState()
{
    AEnemy::InitDeathState();
    if ((TUINT32)m_iRecoil + 1 > 1)
        SetState(STATE_Die);
}

TBOOL AInsectGuard::UpdateDeathState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_Die:
        if (AEnemy::UpdateDeathState(a_fDeltaTime))
            SetState(STATE_Dead);
        break;
    case STATE_Dead:
        return AEnemy::UpdateDeathState(a_fDeltaTime);
    default:
        return TTRUE;
    }
    return TFALSE;
}

const TCHAR *AInsectGuard::GetModelName() { return GetData()->m_szModelName; }

TINT AInsectGuard::GetMaxLife() { return GetData()->m_iMaxLife; }

void AInsectGuard::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

TFLOAT AInsectGuard::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }

TFLOAT AInsectGuard::GetRunSpeed() { return GetData()->m_fRunSpeed; }

TFLOAT AInsectGuard::GetVisualRange() { return GetData()->m_fVisualRange; }

TINT AInsectGuard::GetMaxTasks() { return GetData()->m_iMaxTasks; }

TFLOAT AInsectGuard::GetWidthScale() { return GetData()->m_fWidthScale; }

TFLOAT AInsectGuard::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }

TFLOAT AInsectGuard::GetFidgetFreq() { return GetData()->m_fFidgetFreq; }

TFLOAT AInsectGuard::GetLeaderRange() { return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AInsectGuard_Stripped()
{
    return -1.0f;
}

inline TINT AInsectGuard::GetSquad() { return 9; }
