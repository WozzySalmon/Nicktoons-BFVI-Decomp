// Unit 0x7F0DD324-0x7F0DD94C: ATurfGruntMelee.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/ATurfGruntMelee.h"
#include "game/ATurfGruntMeleeBehaviour.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"

TDEFINE_CLASS(ATurfGruntMelee, AEnemy, 0x10000, 16);

ATurfGruntMelee::ATurfGruntMelee()
{
    m_iHandNode = -1;
    m_fUnused204 = 0.0f;
}

ATurfGruntMelee::~ATurfGruntMelee() {}

void ATurfGruntMelee::Create()
{
    AEnemy::Create();
    m_iHandNode = GetModelComponent()->m_pModelInstance->GetNode("CB_HandR");
}

void ATurfGruntMelee::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

void ATurfGruntMelee::CreateBehaviour() { m_pBehaviour = new ATurfGruntMeleeBehaviour(this); }

void ATurfGruntMelee::CreateSchedule() { m_pSchedule = new ATurfGruntMeleeSchedule(this); }

const TCHAR *ATurfGruntMelee::GetModelName() { return GetData()->m_szModelName; }
TINT ATurfGruntMelee::GetMaxLife() { return GetData()->m_iMaxLife; }
TFLOAT ATurfGruntMelee::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }
TFLOAT ATurfGruntMelee::GetRunSpeed() { return GetData()->m_fRunSpeed; }
TFLOAT ATurfGruntMelee::GetVisualRange() { return GetData()->m_fVisualRange; }
TINT ATurfGruntMelee::GetMaxTasks() { return GetData()->m_iMaxTasks; }
TFLOAT ATurfGruntMelee::GetWidthScale() { return GetData()->m_fWidthScale; }
TFLOAT ATurfGruntMelee::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }
TFLOAT ATurfGruntMelee::GetEruptionRange() { return GetData()->m_fEruptionRange; }

void ATurfGruntMelee::OnEnterState(TINT a_iState)
{
    if (a_iState == STATE_Attack)
        Attack();
    else
        ATurfGrunt::OnEnterState(a_iState);
}

void ATurfGruntMelee::InitIdleState()
{
    if (m_iEntityState < 0 || (m_iEntityState > STATE_Fidget && m_iEntityState != STATE_Fidget2)) {
        m_fFidgetTimer = 1.0f;
        AEnemy::InitIdleState();
    }
}

TBOOL ATurfGruntMelee::UpdateIdleState(TFLOAT a_fDeltaTime)
{
    if (m_iEntityState == STATE_Idle) {
        m_fFidgetTimer -= a_fDeltaTime;
        if (m_fFidgetTimer <= 0.0f) {
            TINT iState;
            if (ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0)
                iState = STATE_Fidget;
            else
                iState = STATE_Fidget2;
            SetState(iState);
        }
    } else if (HasStateTimedOut()) {
        m_fFidgetTimer = 1.0f;
        SetState(STATE_Idle);
    }
    return TFALSE;
}

void ATurfGruntMelee::InitAttackState() { SetState(STATE_AttackStart); }

TBOOL ATurfGruntMelee::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_AttackStart:
    case STATE_Attack:
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    default:
        return HasStateTimedOut();
    }
}

void ATurfGruntMelee::Attack()
{
    CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_TurfGruntMelee, GetData()->m_fMeleeMinDot, GetData()->m_fMeleeRange, GetHalfSize().y * 2.0f, 0.0f,
                        GetData()->m_iAttackDamage, GetData()->m_iAttackRecoil);
}

TFLOAT ATurfGruntMelee::GetLeaderRange() { return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ATurfGruntMelee_Stripped()
{
    return -1.0f;
}

inline TINT ATurfGruntMelee::GetSquad() { return 3; }
