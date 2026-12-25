// Unit 0x7F0E7CCC-0x7F0E80E4: AOozeSandGrunt.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AProjectileManager.h"
#include "game/AOozeSandGrunt.h"
#include "game/AOozeSandGruntBehaviour.h"
#include "game/AModelProjectile.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"

TDEFINE_CLASS(AOozeSandGrunt, ASandGruntMissile, 0x10000, 16);

void AOozeSandGrunt::Create()
{
    AEnemy::Create();
    m_iHandNode = GetModelComponent()->m_pModelInstance->GetNode("Locator_Ball");
}

void AOozeSandGrunt::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

void AOozeSandGrunt::CreateBehaviour() { m_pBehaviour = new AOozeSandGruntBehaviour(this); }

void AOozeSandGrunt::CreateSchedule() { m_pSchedule = new AOozeSandGruntSchedule(this); }

void AOozeSandGrunt::SetupProjectile()
{
    m_pProjectile->m_iDamage = GetData()->m_iAttackDamage;
    m_pProjectile->m_iAttackType = AAttackMessage::ATTACK_OozeSandGrunt;
    m_pProjectile->m_iRecoil = GetData()->m_iAttackRecoil;
    m_pProjectile->m_fRadius = 1.0f;
}

const TCHAR *AOozeSandGrunt::GetModelName() { return GetData()->m_szModelName; }
TINT AOozeSandGrunt::GetMaxLife() { return GetData()->m_iMaxLife; }
TFLOAT AOozeSandGrunt::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }
TFLOAT AOozeSandGrunt::GetRunSpeed() { return GetData()->m_fRunSpeed; }
TFLOAT AOozeSandGrunt::GetVisualRange() { return GetData()->m_fVisualRange; }
TINT AOozeSandGrunt::GetMaxTasks() { return GetData()->m_iMaxTasks; }
TFLOAT AOozeSandGrunt::GetWidthScale() { return GetData()->m_fWidthScale; }
TFLOAT AOozeSandGrunt::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }
TINT AOozeSandGrunt::GetProjectileType() { return PROJECTILETYPE_SandGruntBall2; }
TFLOAT AOozeSandGrunt::GetLeaderRange() { return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AOozeSandGrunt_Stripped()
{
    return -1.0f;
}

inline TINT AOozeSandGrunt::GetSquad() { return 13; }
