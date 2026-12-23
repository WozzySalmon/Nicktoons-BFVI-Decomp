// Registers class AProjectileEctoBolt.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AGenericProjectile.h"

class AProjectileEctoBolt : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileEctoBolt();
    virtual ~AProjectileEctoBolt();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEnemy(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEntity(TUnk7F15C448Result *a_pHit);

    void Reset();

};

TClass *AProjectileEctoBolt::GetClass() const { return &ms_oClass; }
TObject *AProjectileEctoBolt::CreateTObject() { return (TObject *)new AProjectileEctoBolt(); }
TObject *AProjectileEctoBolt::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileEctoBolt(); }
void AProjectileEctoBolt::InitialiseClass() {}
void AProjectileEctoBolt::DeinitialiseClass() {}
TClass AProjectileEctoBolt::ms_oClass("AProjectileEctoBolt", &AGenericProjectile::ms_oClass, AProjectileEctoBolt::CreateTObject, AProjectileEctoBolt::CreateTObjectInPlace,
                       AProjectileEctoBolt::InitialiseClass, AProjectileEctoBolt::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileEctoBolt), 16);

AProjectileEctoBolt::AProjectileEctoBolt()
    : AGenericProjectile(2, new TUnk7F15C758(this, 0.15f, 0x140, 0))
{
}

AProjectileEctoBolt::~AProjectileEctoBolt() {}

void AProjectileEctoBolt::Activate(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
}

void AProjectileEctoBolt::Reset()
{
    AGenericProjectile::Deactivate(TTRUE);
}

void AProjectileEctoBolt::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
}

void AProjectileEctoBolt::OnHitWorld(TUnk7F15C448Result *a_pHit)
{
    Reset();
}

void AProjectileEctoBolt::OnHitEnemy(TUnk7F15C448Result *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Reset();
}

void AProjectileEctoBolt::OnHitEntity(TUnk7F15C448Result *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Reset();
}
