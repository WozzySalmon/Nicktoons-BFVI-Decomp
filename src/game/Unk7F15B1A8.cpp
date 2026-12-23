// Registers class AProjectileThrowingStar.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AGenericProjectile.h"

class AProjectileThrowingStar : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileThrowingStar();
    virtual ~AProjectileThrowingStar();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEnemy(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEntity(TUnk7F15C448Result *a_pHit);

    void Reset();

};

TClass *AProjectileThrowingStar::GetClass() const { return &ms_oClass; }
TObject *AProjectileThrowingStar::CreateTObject() { return (TObject *)new AProjectileThrowingStar(); }
TObject *AProjectileThrowingStar::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileThrowingStar(); }
void AProjectileThrowingStar::InitialiseClass() {}
void AProjectileThrowingStar::DeinitialiseClass() {}
TClass AProjectileThrowingStar::ms_oClass("AProjectileThrowingStar", &AGenericProjectile::ms_oClass, AProjectileThrowingStar::CreateTObject, AProjectileThrowingStar::CreateTObjectInPlace,
                       AProjectileThrowingStar::InitialiseClass, AProjectileThrowingStar::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileThrowingStar), 16);

AProjectileThrowingStar::AProjectileThrowingStar()
    : AGenericProjectile(0xa, new TUnk7F15C758(this, 0.1f, 0x140, 0))
{
}

AProjectileThrowingStar::~AProjectileThrowingStar() {}

void AProjectileThrowingStar::Activate(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
}

void AProjectileThrowingStar::Reset()
{
    AGenericProjectile::Deactivate(TTRUE);
}

void AProjectileThrowingStar::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
}

void AProjectileThrowingStar::OnHitWorld(TUnk7F15C448Result *a_pHit)
{
    Reset();
}

void AProjectileThrowingStar::OnHitEnemy(TUnk7F15C448Result *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Reset();
}

void AProjectileThrowingStar::OnHitEntity(TUnk7F15C448Result *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Reset();
}
