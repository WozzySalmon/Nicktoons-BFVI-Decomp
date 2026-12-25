// Registers class AProjectileDebris.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AProjectileDebris.h"


TClass *AProjectileDebris::GetClass() const { return &ms_oClass; }
TObject *AProjectileDebris::CreateTObject() { return (TObject *)new AProjectileDebris(); }
TObject *AProjectileDebris::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileDebris(); }
void AProjectileDebris::InitialiseClass() {}
void AProjectileDebris::DeinitialiseClass() {}
TClass AProjectileDebris::ms_oClass("AProjectileDebris", &AGenericProjectile::ms_oClass, AProjectileDebris::CreateTObject, AProjectileDebris::CreateTObjectInPlace,
                       AProjectileDebris::InitialiseClass, AProjectileDebris::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileDebris), 16);

AProjectileDebris::AProjectileDebris()
    : AGenericProjectile(7, new AProjectileSphereCollision(this, 0.3f, -0xB1, 1))
{
    m_iNumBounces = 0;
    m_fUnused2E4 = 0.0f;
    m_fUnused2E8 = 0.0f;
    m_fUnused2EC = 0.0f;
    m_fUnused2F0 = 1.0f;
}

AProjectileDebris::~AProjectileDebris() {}

void AProjectileDebris::Activate(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
    m_iNumBounces = 0;
    m_fUnused2E4 = 0.0f;
    m_fUnused2E8 = 0.0f;
    m_fUnused2EC = 0.0f;
    m_fUnused2F0 = 1.0f;
}

void AProjectileDebris::Unk7F157AA0(TINT a_iUnused)
{
}

void AProjectileDebris::Disappear()
{
    Unk7F157AA0(0);
    AGenericProjectile::Deactivate(1);
}

void AProjectileDebris::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
}

void AProjectileDebris::OnHitWorld(AProjectileHit *a_pHit)
{
    if (m_iNumBounces <= 1) {
        TVector4 vDirection = m_vVelocity;
        vDirection.y *= -0.25f;
        m_vVelocity = vDirection;
        m_iNumBounces++;
    } else {
        Disappear();
    }
}
