// Registers class AProjectileWandaStar.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AGenericProjectile.h"

class AProjectileWandaStar : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileWandaStar();
    virtual ~AProjectileWandaStar();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEnemy(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEntity(TUnk7F15C448Result *a_pHit);

    void Reset();

};

TClass *AProjectileWandaStar::GetClass() const { return &ms_oClass; }
TObject *AProjectileWandaStar::CreateTObject() { return (TObject *)new AProjectileWandaStar(); }
TObject *AProjectileWandaStar::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileWandaStar(); }
void AProjectileWandaStar::InitialiseClass() {}
void AProjectileWandaStar::DeinitialiseClass() {}
TClass AProjectileWandaStar::ms_oClass("AProjectileWandaStar", &AGenericProjectile::ms_oClass, AProjectileWandaStar::CreateTObject, AProjectileWandaStar::CreateTObjectInPlace,
                       AProjectileWandaStar::InitialiseClass, AProjectileWandaStar::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileWandaStar), 16);

AProjectileWandaStar::AProjectileWandaStar()
    : AGenericProjectile(8, new TUnk7F15C758(this, 0.1f, 0x140, 0))
{
}

AProjectileWandaStar::~AProjectileWandaStar() {}

void AProjectileWandaStar::Activate(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
}

void AProjectileWandaStar::Reset()
{
    AGenericProjectile::Deactivate(TTRUE);
}

void AProjectileWandaStar::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
}

void AProjectileWandaStar::OnHitWorld(TUnk7F15C448Result *a_pHit)
{
    Reset();
}

void AProjectileWandaStar::OnHitEnemy(TUnk7F15C448Result *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Reset();
}

void AProjectileWandaStar::OnHitEntity(TUnk7F15C448Result *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Reset();
}
