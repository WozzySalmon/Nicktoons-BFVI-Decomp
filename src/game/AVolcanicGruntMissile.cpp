// Unit 0x7F0E0EC8-0x7F0E12EC: AVolcanicGruntMissile.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AProjectileManager.h"
#include "game/AVolcanicGruntMissile.h"
#include "game/AVolcanicGruntMissileBehaviour.h"
#include "game/AModelProjectile.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"

TDEFINE_CLASS(AVolcanicGruntMissile, ASandGruntMissile, 0x10000, 16);

AVolcanicGruntMissile::AVolcanicGruntMissile()
{
    m_iUnused210 = 0;
}

AVolcanicGruntMissile::~AVolcanicGruntMissile() {}

void AVolcanicGruntMissile::Create()
{
    AEnemy::Create();
    m_iHandNode = GetModelComponent()->m_pModelInstance->GetNode("Locator_Ball");
}

void AVolcanicGruntMissile::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

void AVolcanicGruntMissile::CreateBehaviour() { m_pBehaviour = new AVolcanicGruntMissileBehaviour(this); }

void AVolcanicGruntMissile::CreateSchedule() { m_pSchedule = new AVolcanicGruntMissileSchedule(this); }

void AVolcanicGruntMissile::SetupProjectile()
{
    m_pProjectile->m_iDamage = GetData()->m_iAttackDamage;
    m_pProjectile->m_iAttackType = AAttackMessage::ATTACK_VolcanicGruntMissile;
    m_pProjectile->m_iRecoil = GetData()->m_iAttackRecoil;
    m_pProjectile->m_fRadius = 1.0f;
}

const TCHAR *AVolcanicGruntMissile::GetModelName() { return GetData()->m_szModelName; }
TINT AVolcanicGruntMissile::GetMaxLife() { return GetData()->m_iMaxLife; }
TFLOAT AVolcanicGruntMissile::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }
TFLOAT AVolcanicGruntMissile::GetRunSpeed() { return GetData()->m_fRunSpeed; }
TFLOAT AVolcanicGruntMissile::GetVisualRange() { return GetData()->m_fVisualRange; }
TINT AVolcanicGruntMissile::GetMaxTasks() { return GetData()->m_iMaxTasks; }
TFLOAT AVolcanicGruntMissile::GetWidthScale() { return GetData()->m_fWidthScale; }
TFLOAT AVolcanicGruntMissile::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }
TINT AVolcanicGruntMissile::GetProjectileType() { return PROJECTILETYPE_VolcanicGrunt; }
TFLOAT AVolcanicGruntMissile::GetLeaderRange() { return GetData()->m_fLeaderRange * GetData()->m_fLeaderRange; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AVolcanicGruntMissile_Stripped()
{
    return -1.0f;
}

inline TINT AVolcanicGruntMissile::GetSquad() { return 8; }
