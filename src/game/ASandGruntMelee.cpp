// Unit 0x7F0DAEA4-0x7F0DB674: ASandGruntMelee.
#include <new>
#include "game/AEnemyBehaviour.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/ASandGruntMelee.h"
#include "game/ASandGruntMeleeBehaviour.h"
#include "toshi/TMemory.h"
#include "game/AModelFactory.h"
#include "toshi/TModelSceneObject.h"
#include "game/AAttackMessage.h"


TDEFINE_CLASS(ASandGruntMelee, ASandGrunt, 0x10000, 16);

ASandGruntMelee::ASandGruntMelee()
    : m_iLeftFistNode(-1), m_iRightFistNode(-1), m_pLeftFist(TNULL), m_pRightFist(TNULL)
{
}

ASandGruntMelee::~ASandGruntMelee()
{
    if (m_pLeftFist)
        AModelFactory::ms_pSingleton->DestroyInstance(m_pLeftFist);
    if (m_pRightFist)
        AModelFactory::ms_pSingleton->DestroyInstance(m_pRightFist);
}

void ASandGruntMelee::Create()
{
    AEnemy::Create();
    m_iLeftFistNode = GetModelComponent()->m_pModelInstance->GetNode("Locator_L_Fist");
    m_iRightFistNode = GetModelComponent()->m_pModelInstance->GetNode("Locator_R_Fist");
    m_pLeftFist = AModelFactory::ms_pSingleton->CreateInstance("sandgrunt_L_fist.trb", 1);
    m_pRightFist = AModelFactory::ms_pSingleton->CreateInstance("sandgrunt_R_fist.trb", 1);
}

void ASandGruntMelee::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

void ASandGruntMelee::SetVisible(TBOOL a_bVisible)
{
    if (m_pLeftFist && m_pRightFist) {
        m_pRightFist->SetVisible(a_bVisible);
        m_pLeftFist->SetVisible(a_bVisible);
    }
    AEnemy::SetVisible(a_bVisible);
}

void ASandGruntMelee::SetAlpha(TFLOAT a_fAlpha)
{
    if (m_pLeftFist && m_pRightFist) {
        m_pLeftFist->m_pSceneObject->SetOpacity(a_fAlpha);
        m_pRightFist->m_pSceneObject->SetOpacity(a_fAlpha);
    }
    AEnemy::SetAlpha(a_fAlpha);
}

void ASandGruntMelee::CreateBehaviour() { m_pBehaviour = new ASandGruntMeleeBehaviour(this); }

void ASandGruntMelee::CreateSchedule() { m_pSchedule = new ASandGruntMeleeSchedule(this); }

void ASandGruntMelee::Tick(TFLOAT a_fDeltaTime)
{
    ASandGrunt::Tick(a_fDeltaTime);
    UpdateFists();
}

void ASandGruntMelee::UpdateFists()
{
    if ((GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High) {
        TMatrix44 oMatrix;
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iLeftFistNode, &oMatrix);
        m_pLeftFist->SetMatrix(oMatrix);
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iRightFistNode, &oMatrix);
        m_pRightFist->SetMatrix(oMatrix);
    } else {
        m_pLeftFist->SetMatrix(m_oMatrix);
        m_pRightFist->SetMatrix(m_oMatrix);
    }
}

void ASandGruntMelee::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Attack:
    case STATE_AttackEnd:
        HitMelee();
        break;
    default:
        ASandGrunt::OnEnterState(a_iState);
        break;
    }
}

void ASandGruntMelee::InitAttackState() { SetState(STATE_AttackStart); }

TBOOL ASandGruntMelee::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_AttackStart:
        ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
        // fall through
    case STATE_Attack:
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    default:
        return HasStateTimedOut();
    }
}

void ASandGruntMelee::HitMelee()
{
    CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_SandGruntMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRangeMax, GetHalfSize().y * 2.0f,
                        0.0f, GetData()->m_iAttackDamage, GetData()->m_iAttackRecoil);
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
