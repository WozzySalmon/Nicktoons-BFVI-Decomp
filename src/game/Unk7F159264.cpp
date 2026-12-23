// Registers class AProjectilePeeler.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AGenericProjectile.h"

class AProjectilePeeler : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectilePeeler();

    AProjectilePeeler();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEnemy(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEntity(TUnk7F15C448Result *a_pHit);

    void Reset();

};

TClass *AProjectilePeeler::GetClass() const { return &ms_oClass; }
TObject *AProjectilePeeler::CreateTObject() { return (TObject *)new AProjectilePeeler(); }
TObject *AProjectilePeeler::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectilePeeler(); }
void AProjectilePeeler::InitialiseClass() {}
void AProjectilePeeler::DeinitialiseClass() {}
TClass AProjectilePeeler::ms_oClass("AProjectilePeeler", &AGenericProjectile::ms_oClass, AProjectilePeeler::CreateTObject, AProjectilePeeler::CreateTObjectInPlace,
                       AProjectilePeeler::InitialiseClass, AProjectilePeeler::DeinitialiseClass, 0x10000,
                       sizeof(AProjectilePeeler), 16);

AProjectilePeeler::AProjectilePeeler()
    : AGenericProjectile(9, new TUnk7F15C758(this, 0.15f, 0x140, 0)) {}

AProjectilePeeler::~AProjectilePeeler() {}

void AProjectilePeeler::Activate(ABaseEntity *a_pOwner) { AGenericProjectile::Activate(a_pOwner); }

void AProjectilePeeler::Reset() { AGenericProjectile::Deactivate(TTRUE); }

void AProjectilePeeler::Tick(TFLOAT a_fDeltaTime) { AGenericProjectile::Tick(a_fDeltaTime); }

void AProjectilePeeler::OnHitWorld(TUnk7F15C448Result *a_pHit) { Reset(); }

void AProjectilePeeler::OnHitEnemy(TUnk7F15C448Result *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Reset();
}

void AProjectilePeeler::OnHitEntity(TUnk7F15C448Result *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Reset();
}
