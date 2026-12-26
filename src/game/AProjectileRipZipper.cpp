// Registers class AProjectileRipZipper.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/ACharEntity.h"
#include "game/AProjectileRipZipper.h"
#include "game/APropCatapult.h"
#include "game/AAttackMessage.h"

TClass *AProjectileRipZipper::GetClass() const { return &ms_oClass; }
TObject *AProjectileRipZipper::CreateTObject() { return (TObject *)new AProjectileRipZipper(); }
TObject *AProjectileRipZipper::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileRipZipper(); }
void AProjectileRipZipper::InitialiseClass() {}
void AProjectileRipZipper::DeinitialiseClass() {}
TClass AProjectileRipZipper::ms_oClass("AProjectileRipZipper", &AGenericProjectile::ms_oClass, AProjectileRipZipper::CreateTObject, AProjectileRipZipper::CreateTObjectInPlace,
                       AProjectileRipZipper::InitialiseClass, AProjectileRipZipper::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileRipZipper), 16);

AProjectileRipZipper::AProjectileRipZipper()
    : AGenericProjectile(0x17, new AProjectileSphereCollision(this, 0.0f, -0x93, 0))
{
}

AProjectileRipZipper::~AProjectileRipZipper() {}

void AProjectileRipZipper::ActivateWithRadius(ABaseEntity *a_pOwner, TFLOAT a_fRadius)
{
    m_iAttackType = AAttackMessage::ATTACK_Other;
    m_iDamage = 4;
    m_iRecoil = ACharEntity::RECOIL_BlownUp;
    m_uiProjectileFlags |= 0xe;
    AGenericProjectile::Activate(a_pOwner);
    ((AProjectileSphereCollision *)m_pCollision)->m_fRadius = a_fRadius;
}

void AProjectileRipZipper::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
}

void AProjectileRipZipper::OnHitWorld(AProjectileHit *a_pHit)
{
    Deactivate(TTRUE);
}

void AProjectileRipZipper::OnHitEnemy(AProjectileHit *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Deactivate(TTRUE);
}

void AProjectileRipZipper::OnHitPlayer(AProjectileHit *a_pHit)
{
    APropCatapult *pCatapult = (APropCatapult *)m_pOwner;
    if (pCatapult->IsA(&APropCatapult::ms_oClass) &&
        a_pHit->m_pEntity == pCatapult->m_pUser)
        return;

    m_iDamage = 0;
    AGenericProjectile::HitEntity(a_pHit);
    Deactivate(TTRUE);
}

void AProjectileRipZipper::OnHitEntity(AProjectileHit *a_pHit)
{
    if (a_pHit->m_pEntity != GetOwner())
    {
        AGenericProjectile::HitEntity(a_pHit);
        Deactivate(TTRUE);
    }
}

TFLOAT AProjectileRipZipper::UnkStripped() { return -1.0f; }
