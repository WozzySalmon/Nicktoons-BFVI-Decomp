// Unit 0x7F0E0678-0x7F0E0B0C: AVolcanicGruntMelee.
#include <new>
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AVolcanicGruntMelee.h"
#include "game/AVolcanicGruntMeleeBehaviour.h"
#include "toshi/TMemory.h"
#include "game/AModelFactory.h"
#include "game/AAttackMessage.h"


TDEFINE_CLASS(AVolcanicGruntMelee, ASandGruntMelee, 0x10000, 16);

AVolcanicGruntMelee::AVolcanicGruntMelee()
{
    m_iUnused210 = 0;
}

AVolcanicGruntMelee::~AVolcanicGruntMelee() {}

void AVolcanicGruntMelee::Create()
{
    AEnemy::Create();
    m_iLeftFistNode = GetModelComponent()->m_pModelInstance->GetNode("Locator_L_Fist");
    m_iRightFistNode = GetModelComponent()->m_pModelInstance->GetNode("Locator_R_Fist");
    m_pLeftFist = AModelFactory::ms_pSingleton->CreateInstance("volcanicgrunt_L_fist.trb", 1);
    m_pRightFist = AModelFactory::ms_pSingleton->CreateInstance("volcanicgrunt_R_fist.trb", 1);
}

void AVolcanicGruntMelee::OnDataLoad()
{
    ASandGruntMelee::OnDataLoad();
    SetBBox(*GetData()->m_pvHalfSize);
}

void AVolcanicGruntMelee::CreateBehaviour() { m_pBehaviour = new AVolcanicGruntMeleeBehaviour(this); }

void AVolcanicGruntMelee::CreateSchedule() { m_pSchedule = new AVolcanicGruntMeleeSchedule(this); }

void AVolcanicGruntMelee::HitMelee()
{
    CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_VolcanicGruntMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRangeMax, GetHalfSize().y * 2.0f,
                        0.0f, GetData()->m_iAttackDamage, GetData()->m_iAttackRecoil);
}

const TCHAR *AVolcanicGruntMelee::GetModelName() { return GetData()->m_szModelName; }
TINT AVolcanicGruntMelee::GetMaxLife() { return GetData()->m_iMaxLife; }
TFLOAT AVolcanicGruntMelee::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }
TFLOAT AVolcanicGruntMelee::GetRunSpeed() { return GetData()->m_fRunSpeed; }
TFLOAT AVolcanicGruntMelee::GetVisualRange() { return GetData()->m_fVisualRange; }
TINT AVolcanicGruntMelee::GetMaxTasks() { return GetData()->m_iMaxTasks; }
TFLOAT AVolcanicGruntMelee::GetWidthScale() { return GetData()->m_fWidthScale; }
TFLOAT AVolcanicGruntMelee::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }
TFLOAT AVolcanicGruntMelee::GetLeaderRange() { return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AVolcanicGruntMelee_Stripped()
{
    return -1.0f;
}

inline TINT AVolcanicGruntMelee::GetSquad() { return 7; }
