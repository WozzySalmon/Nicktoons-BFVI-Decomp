// Unit 0x7F156850-0x7F156D28: AProjectileCoconutNuke, a coconut fired by a
// catapult.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMatrix44.h"
#include "game/ACharEntity.h"
#include "game/AModelFactory.h"
#include "toshi/TObject.h"
#include "game/AProjectileCoconutNuke.h"
#include "game/AModelInstance.h"
#include "game/APropCatapult.h"
#include "game/AAttackMessage.h"

TDEFINE_CLASS(AProjectileCoconutNuke, AGenericProjectile, 0x10000, 16);

AProjectileCoconutNuke::AProjectileCoconutNuke()
    : AGenericProjectile(1, new AProjectileSphereCollision(this, 0.0f, 320, 0)), m_pModel(TNULL)
{
    m_pModel = AModelFactory::ms_pSingleton->CreateInstance("ALL_coconuke.trb", 1);
    m_pModel->SetMatrix(TMatrix44::IDENTITY);
    m_pModel->m_uiFlags &= ~1;
}

AProjectileCoconutNuke::~AProjectileCoconutNuke()
{
    AModelFactory::ms_pSingleton->DestroyInstance(m_pModel);
    m_pModel = TNULL;
}

void AProjectileCoconutNuke::Fire(ABaseEntity *a_pOwner, TFLOAT a_fRadius)
{
    m_iAttackType = AAttackMessage::ATTACK_Other;
    m_iDamage = 4;
    m_iRecoil = ACharEntity::RECOIL_BlownUp;
    m_uiProjectileFlags |= 0xC;
    AGenericProjectile::Activate(a_pOwner);
    ((AProjectileSphereCollision *)m_pCollision)->m_fRadius = a_fRadius;
    m_pModel->m_uiFlags |= 1;
    m_pModel->Update(0.1f);
    m_pModel->SetPosition(m_vPosition);
}

void AProjectileCoconutNuke::Deactivate(TBOOL a_bExplode)
{
    m_pModel->m_uiFlags &= ~1;
    AGenericProjectile::Deactivate(a_bExplode);
}

void AProjectileCoconutNuke::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
    m_pModel->SetPosition(m_vPosition);
}

void AProjectileCoconutNuke::OnHitWorld(AProjectileHit *a_pHit)
{
    Deactivate(TTRUE);
}

void AProjectileCoconutNuke::OnHitEnemy(AProjectileHit *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Deactivate(TTRUE);
}

void AProjectileCoconutNuke::OnHitPlayer(AProjectileHit *a_pHit)
{
    if (a_pHit->m_pEntity != GetOwner()) {
        m_iDamage = 0;
        AGenericProjectile::HitEntity(a_pHit);
        Deactivate(TTRUE);
    }
}

void AProjectileCoconutNuke::OnHitEntity(AProjectileHit *a_pHit)
{
    if (!a_pHit->m_pEntity->IsA(&APropCatapult::ms_oClass)) {
        AGenericProjectile::HitEntity(a_pHit);
        Deactivate(TTRUE);
    }
}

TFLOAT AProjectileCoconutNuke::UnkStripped() { return -1.0f; }
