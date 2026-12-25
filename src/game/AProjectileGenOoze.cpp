// Unit 0x7F157F78-0x7F158224: AProjectileGenOoze, what an APropGenerator fires.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AProjectileGenOoze.h"
#include "game/APropGenerator.h"
#include "game/APropTriggerConstantEnemy.h"

TClass *AProjectileGenOoze::GetClass() const { return &ms_oClass; }
TObject *AProjectileGenOoze::CreateTObject() { return (TObject *)new AProjectileGenOoze(); }
TObject *AProjectileGenOoze::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileGenOoze(); }
void AProjectileGenOoze::InitialiseClass() {}
void AProjectileGenOoze::DeinitialiseClass() {}
TClass AProjectileGenOoze::ms_oClass("AProjectileGenOoze", &AGenericProjectile::ms_oClass, AProjectileGenOoze::CreateTObject, AProjectileGenOoze::CreateTObjectInPlace,
                       AProjectileGenOoze::InitialiseClass, AProjectileGenOoze::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileGenOoze), 16);

AProjectileGenOoze::AProjectileGenOoze()
    : AGenericProjectile(0x10, new AProjectileSphereCollision(this, 0.279f, -0xb1, 0))
{
    m_vTarget = TVector4::VEC_ZERO;
}

AProjectileGenOoze::~AProjectileGenOoze() {}

void AProjectileGenOoze::OnHitWorld(AProjectileHit *a_pHit)
{
    TVector4 vTarget = m_vTarget;
    ((APropGenerator *)m_pOwner)->m_pTrigger->OnLanded(vTarget);
    Deactivate(1);
}

TFLOAT AProjectileGenOoze::UnkStripped() { return -1.0f; }
