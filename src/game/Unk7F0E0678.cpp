// Unit 0x7F0E0678-0x7F0E0B0C: AVolcanicGruntMelee.
#include <new>
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AVolcanicGruntMelee.h"
#include "game/AVolcanicGruntMeleeBehaviour.h"
#include "toshi/TMemory.h"
#include "toshi/TModelManager.h"

extern TModelManager *lbl_80135124;

TDEFINE_CLASS(AVolcanicGruntMelee, ASandGruntMelee, 0x10000, 16);

AVolcanicGruntMelee::AVolcanicGruntMelee()
{
    m_iUnk210 = 0;
}

AVolcanicGruntMelee::~AVolcanicGruntMelee() {}

void AVolcanicGruntMelee::Unk7F0C211C()
{
    AEnemy::Unk7F0C211C();
    m_iLeftFistNode = Unk7F0C2918()->m_pModelInstance->GetNode("Locator_L_Fist");
    m_iRightFistNode = Unk7F0C2918()->m_pModelInstance->GetNode("Locator_R_Fist");
    m_pLeftFist = lbl_80135124->CreateModelInstance("volcanicgrunt_L_fist.trb", 1);
    m_pRightFist = lbl_80135124->CreateModelInstance("volcanicgrunt_R_fist.trb", 1);
}

void AVolcanicGruntMelee::Unk7F0C27F8()
{
    ASandGruntMelee::Unk7F0C27F8();
    Unk7F0C2284(*GetData()->m_pvHalfSize);
}

void AVolcanicGruntMelee::CreateBehaviour() { m_pBehaviour = new AVolcanicGruntMeleeBehaviour(this); }

void AVolcanicGruntMelee::CreateSchedule() { m_pSchedule = new AVolcanicGruntMeleeSchedule(this); }

void AVolcanicGruntMelee::HitMelee()
{
    CheckMeleeCollision(0.0f, 6, 34, GetData()->m_fAttackMinDot, GetData()->m_fAttackRangeMax, GetHalfSize().y * 2.0f,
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
