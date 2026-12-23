// Unit 0x7F0E6664-0x7F0E6F68: ADamnBird.
#include <new>
#include "game/ADamnBird.h"
#include "game/ADamnBirdBehaviour.h"
#include "game/ADamnBirdEgg.h"
#include "game/AEntityModelComponent.h"
#include "game/ARandom.h"
#include "game/TUnk7F0BE9A4.h"
#include "toshi/TMemory.h"

extern const TFLOAT g_fOnGroundTime __asm__("lbl_80136B44");

TDEFINE_CLASS(ADamnBird, AEnemy, 0x10000, 16);

ADamnBird::ADamnBird()
{
    m_pEgg = new ADamnBirdEgg(this);
    m_uiEnemyFlags |= ENEMYFLAG_NoHitEffects;
}

ADamnBird::~ADamnBird() { delete m_pEgg; }

void ADamnBird::SetActive(TBOOL a_bActive, TBOOL a_bUnk)
{
    AEnemy::SetActive(a_bActive, TFALSE);
    m_pEgg->SetState(ADamnBirdEgg::STATE_None);
    if (a_bActive && m_pUnk178)
        GetSchedule()->StartSchedule(25);
}

void ADamnBird::CreateBehaviour() { m_pBehaviour = new ADamnBirdBehaviour(this); }

void ADamnBird::CreateSchedule() { m_pSchedule = new ADamnBirdSchedule(this); }

void ADamnBird::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    AEnemy::Unk7F0C210C(a_fDeltaTime);
    m_pEgg->Update(a_fDeltaTime);
}

TBOOL ADamnBird::CanPlayFallSchedule()
{
    TBOOL bResult = TFALSE;
    if (GetSchedule()->GetActiveSchedule() != 25 && AEnemy::CanPlayFallSchedule())
        bResult = TTRUE;
    return bResult;
}

void ADamnBird::Unk7F0C29C0(TINT a_iState)
{
    switch (a_iState) {
    case STATE_InEgg:
        GetMotor()->m_uiUnk04 = TFALSE;
        Unk7F0C2808(TFALSE);
        m_pEgg->SetState(ADamnBirdEgg::STATE_Shake);
        break;
    case STATE_Hatch: {
        GetMotor()->m_uiUnk04 = TTRUE;
        TVector4 vPosition;
        m_pEgg->GetBirdPosition(vPosition);
        Unk7F0C2838(vPosition);
        Unk7F0C2808(TTRUE);
        m_pEgg->SetState(ADamnBirdEgg::STATE_Hatch);
        break;
    }
    case STATE_HatchLand:
        m_pEgg->SetState(ADamnBirdEgg::STATE_None);
        break;
    case STATE_Peck:
        CheckMeleeCollision(0.0f, 6, 17, GetData()->m_fPeckMinDot, GetData()->m_fAttackRangeMax, GetHalfSize().y * 2.0f,
                            0.0f, GetData()->m_iAttackRecoil, GetData()->m_iPeckRecoil);
        break;
    default:
        AEnemy::Unk7F0C29C0(a_iState);
        break;
    }
}

void ADamnBird::InitAttackState() { SetState(19); }

TBOOL ADamnBird::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    if (GetState() == STATE_PeckStart || GetState() == STATE_Peck) {
        if (Unk7F0C21CC())
            SetState(m_iUnk0C + 1);
        return TFALSE;
    }
    return Unk7F0C21CC();
}

void ADamnBird::InitTask28State() { SetState(22); }

TBOOL ADamnBird::UpdateTask28State(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TFALSE;
    switch (m_iUnk0C) {
    case STATE_InEgg:
        if (Unk7F0C471C())
            SetState(STATE_Hatch);
        break;
    case STATE_Hatch:
        if (Unk7F0C471C() || GetMotor()->IsOnGround(g_fOnGroundTime))
            SetState(STATE_HatchLand);
        break;
    case STATE_HatchLand:
        bResult = Unk7F0C471C();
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
    return Unk7F0C471C();
}

TFLOAT ADamnBird::GetStateTime() { return m_fUnk6C; }

const TCHAR *ADamnBird::GetModelName() { return GetData()->m_szModelName; }

TINT ADamnBird::GetMaxLife() { return GetData()->m_iMaxLife; }

void ADamnBird::Unk7F0C27F8()
{
    Unk7F0C2284(*GetData()->m_pvHalfSize);
    AEnemy::Unk7F0C27F8();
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
