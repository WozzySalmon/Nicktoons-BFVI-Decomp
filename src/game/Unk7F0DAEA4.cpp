// Unit 0x7F0DAEA4-0x7F0DB674: ASandGruntMelee.
#include <new>
#include "game/AEnemyBehaviour.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/ASandGruntMelee.h"
#include "game/ASandGruntMeleeBehaviour.h"
#include "toshi/TMemory.h"
#include "toshi/TModelManager.h"
#include "toshi/Unk7F17BC10.h"

extern TModelManager *lbl_80135124;

TDEFINE_CLASS(ASandGruntMelee, ASandGrunt, 0x10000, 16);

ASandGruntMelee::ASandGruntMelee()
    : m_iLeftFistNode(-1), m_iRightFistNode(-1), m_pLeftFist(TNULL), m_pRightFist(TNULL)
{
}

ASandGruntMelee::~ASandGruntMelee()
{
    if (m_pLeftFist)
        lbl_80135124->DestroyModelInstance(m_pLeftFist);
    if (m_pRightFist)
        lbl_80135124->DestroyModelInstance(m_pRightFist);
}

void ASandGruntMelee::Unk7F0C211C()
{
    AEnemy::Unk7F0C211C();
    m_iLeftFistNode = Unk7F0C2918()->m_pModelInstance->GetNode("Locator_L_Fist");
    m_iRightFistNode = Unk7F0C2918()->m_pModelInstance->GetNode("Locator_R_Fist");
    m_pLeftFist = lbl_80135124->CreateModelInstance("sandgrunt_L_fist.trb", 1);
    m_pRightFist = lbl_80135124->CreateModelInstance("sandgrunt_R_fist.trb", 1);
}

void ASandGruntMelee::Unk7F0C27F8()
{
    Unk7F0C2284(*GetData()->m_pvHalfSize);
    AEnemy::Unk7F0C27F8();
}

void ASandGruntMelee::Unk7F0C2808(TBOOL a_bVisible)
{
    if (m_pLeftFist && m_pRightFist) {
        m_pRightFist->SetVisible(a_bVisible);
        m_pLeftFist->SetVisible(a_bVisible);
    }
    AEnemy::Unk7F0C2808(a_bVisible);
}

void ASandGruntMelee::SetAlpha(TFLOAT a_fAlpha)
{
    if (m_pLeftFist && m_pRightFist) {
        m_pLeftFist->m_pUnk4C->SetOpacity(a_fAlpha);
        m_pRightFist->m_pUnk4C->SetOpacity(a_fAlpha);
    }
    AEnemy::SetAlpha(a_fAlpha);
}

void ASandGruntMelee::CreateBehaviour() { m_pBehaviour = new ASandGruntMeleeBehaviour(this); }

void ASandGruntMelee::CreateSchedule() { m_pSchedule = new ASandGruntMeleeSchedule(this); }

void ASandGruntMelee::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    ASandGrunt::Unk7F0C210C(a_fDeltaTime);
    UpdateFists();
}

void ASandGruntMelee::UpdateFists()
{
    if ((GetFlags() & 0xE00) == 0x800) {
        TMatrix44 oMatrix;
        Unk7F0C2918()->m_pModelInstance->GetBoneMatrix(m_iLeftFistNode, &oMatrix);
        m_pLeftFist->SetMatrix(oMatrix);
        Unk7F0C2918()->m_pModelInstance->GetBoneMatrix(m_iRightFistNode, &oMatrix);
        m_pRightFist->SetMatrix(oMatrix);
    } else {
        m_pLeftFist->SetMatrix(m_oMatrix);
        m_pRightFist->SetMatrix(m_oMatrix);
    }
}

void ASandGruntMelee::Unk7F0C29C0(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Attack:
    case STATE_AttackEnd:
        HitMelee();
        break;
    default:
        ASandGrunt::Unk7F0C29C0(a_iState);
        break;
    }
}

void ASandGruntMelee::InitAttackState() { SetState(STATE_AttackStart); }

TBOOL ASandGruntMelee::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    switch (m_iUnk0C) {
    case STATE_AttackStart:
        ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
        // fall through
    case STATE_Attack:
        if (Unk7F0C21CC())
            SetState(m_iUnk0C + 1);
        return TFALSE;
    default:
        return Unk7F0C21CC();
    }
}

void ASandGruntMelee::HitMelee()
{
    CheckMeleeCollision(6, 18, 0.0f, GetData()->m_fAttackMinDot, GetData()->m_fAttackRangeMax, GetHalfSize().y * 2.0f, 0.0f,
                        GetData()->m_iAttackDamage, GetData()->m_iAttackRecoil);
}

const TCHAR *ASandGruntMelee::GetModelName() { return GetData()->m_szModelName; }
TINT ASandGruntMelee::GetMaxLife() { return GetData()->m_iMaxLife; }
TFLOAT ASandGruntMelee::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }
TFLOAT ASandGruntMelee::GetRunSpeed() { return GetData()->m_fRunSpeed; }
TFLOAT ASandGruntMelee::GetVisualRange() { return GetData()->m_fVisualRange; }
TINT ASandGruntMelee::GetMaxTasks() { return GetData()->m_iMaxTasks; }
TFLOAT ASandGruntMelee::GetWidthScale() { return GetData()->m_fWidthScale; }
TFLOAT ASandGruntMelee::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }
TFLOAT ASandGruntMelee::GetLeaderRange() { return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandGruntMelee_Stripped()
{
    return -1.0f;
}

inline TINT ASandGruntMelee::GetSquad() { return 0; }
