// Unit 0x7F0E6664-0x7F0E6F68: ADamnBird.
#include <new>
#include "game/AEnemySchedule.h"
#include "game/ADamnBird.h"
#include "game/ADamnBirdBehaviour.h"
#include "game/ADamnBirdEgg.h"
#include "game/AEntityModelComponent.h"
#include "game/ARandom.h"
#include "game/AGndMotorComponent.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"
#include "game/AMoveConstants.h"


TDEFINE_CLASS(ADamnBird, AEnemy, 0x10000, 16);

ADamnBird::ADamnBird()
{
    m_pEgg = new ADamnBirdEgg(this);
    m_uiEnemyFlags |= ENEMYFLAG_NoHitEffects;
}

ADamnBird::~ADamnBird() { delete m_pEgg; }

void ADamnBird::SetActive(TBOOL a_bActive, TBOOL a_bHidden)
{
    AEnemy::SetActive(a_bActive, TFALSE);
    m_pEgg->SetState(ADamnBirdEgg::STATE_None);
    if (a_bActive && m_pSpawner)
        GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Spawn);
}

void ADamnBird::CreateBehaviour() { m_pBehaviour = new ADamnBirdBehaviour(this); }

void ADamnBird::CreateSchedule() { m_pSchedule = new ADamnBirdSchedule(this); }

void ADamnBird::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    m_pEgg->Update(a_fDeltaTime);
}

TBOOL ADamnBird::CanPlayFallSchedule()
{
    TBOOL bResult = TFALSE;
    if (GetSchedule()->GetActiveSchedule() != AEnemySchedule::ENEMYSCHEDULE_Spawn && AEnemy::CanPlayFallSchedule())
        bResult = TTRUE;
    return bResult;
}

void ADamnBird::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_InEgg:
        GetMotor()->m_bEnabled = TFALSE;
        SetVisible(TFALSE);
        m_pEgg->SetState(ADamnBirdEgg::STATE_Shake);
        break;
    case STATE_Hatch: {
        GetMotor()->m_bEnabled = TTRUE;
        TVector4 vPosition;
        m_pEgg->GetBirdPosition(vPosition);
        SetPosition(vPosition);
        SetVisible(TTRUE);
        m_pEgg->SetState(ADamnBirdEgg::STATE_Hatch);
        break;
    }
    case STATE_HatchLand:
        m_pEgg->SetState(ADamnBirdEgg::STATE_None);
        break;
    case STATE_Peck:
        CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_DamnBirdPeck, GetData()->m_fPeckMinDot, GetData()->m_fAttackRangeMax, GetHalfSize().y * 2.0f,
                            0.0f, GetData()->m_iAttackRecoil, GetData()->m_iPeckRecoil);
        break;
    default:
        AEnemy::OnEnterState(a_iState);
        break;
    }
}

void ADamnBird::InitAttackState() { SetState(19); }

TBOOL ADamnBird::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    if (GetState() == STATE_PeckStart || GetState() == STATE_Peck) {
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    }
    return HasStateTimedOut();
}

void ADamnBird::InitAppearState() { SetState(22); }

TBOOL ADamnBird::UpdateAppearState(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TFALSE;
    switch (m_iEntityState) {
    case STATE_InEgg:
        if (HasStateFinished())
            SetState(STATE_Hatch);
        break;
    case STATE_Hatch:
        if (HasStateFinished() || GetMotor()->IsOnGround(g_fOnGroundTime))
            SetState(STATE_HatchLand);
        break;
    case STATE_HatchLand:
        bResult = HasStateFinished();
        break;
    }
    return bResult;
}

void ADamnBird::InitFidgetState()
{
    SetState(ARandom::GetSingleton()->m_oRandom.GetFloat() < 0.5f ? STATE_Fidget : STATE_Fidget2);
}

TBOOL ADamnBird::UpdateFidgetState(TFLOAT a_fDeltaTime)
{
    return HasStateFinished();
}

TFLOAT ADamnBird::GetStateTime() { return m_fStateTime; }

const TCHAR *ADamnBird::GetModelName() { return GetData()->m_szModelName; }

TINT ADamnBird::GetMaxLife() { return GetData()->m_iMaxLife; }

void ADamnBird::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

TFLOAT ADamnBird::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }

TFLOAT ADamnBird::GetRunSpeed() { return GetData()->m_fRunSpeed; }

TFLOAT ADamnBird::GetVisualRange() { return GetData()->m_fVisualRange; }

TINT ADamnBird::GetMaxTasks() { return GetData()->m_iMaxTasks; }

TFLOAT ADamnBird::GetWidthScale() { return GetData()->m_fWidthScale; }

TFLOAT ADamnBird::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }

TFLOAT ADamnBird::GetFidgetFreq() { return GetData()->m_fFidgetFreq; }

TFLOAT ADamnBird::GetLeaderRange() { return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ADamnBird_Stripped()
{
    return -1.0f;
}

inline TINT ADamnBird::GetSquad() { return 12; }
