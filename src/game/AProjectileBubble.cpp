// AProjectileBubble, a bubble that bursts where it hits.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AGenericProjectile.h"

class AProjectileBubble : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileBubble();
    virtual ~AProjectileBubble();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEnemy(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEntity(TUnk7F15C448Result *a_pHit);

    void Reset();
};

TClass *AProjectileBubble::GetClass() const { return &ms_oClass; }
TObject *AProjectileBubble::CreateTObject() { return (TObject *)new AProjectileBubble(); }
TObject *AProjectileBubble::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileBubble(); }
void AProjectileBubble::InitialiseClass() {}
void AProjectileBubble::DeinitialiseClass() {}
TClass AProjectileBubble::ms_oClass("AProjectileBubble", &AGenericProjectile::ms_oClass, AProjectileBubble::CreateTObject, AProjectileBubble::CreateTObjectInPlace,
                       AProjectileBubble::InitialiseClass, AProjectileBubble::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileBubble), 16);

AProjectileBubble::AProjectileBubble()
    : AGenericProjectile(4, new TUnk7F15C758(this, 0.15f, 0x140, 0))
{
}

AProjectileBubble::~AProjectileBubble() {}

void AProjectileBubble::Activate(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
}

void AProjectileBubble::Reset()
{
    AGenericProjectile::Deactivate(TTRUE);
}

void AProjectileBubble::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
}

void AProjectileBubble::OnHitWorld(TUnk7F15C448Result *a_pHit)
{
    DamageAround(a_pHit->m_vPosition);
    Reset();
}

void AProjectileBubble::OnHitEnemy(TUnk7F15C448Result *a_pHit)
{
    DamageAround(a_pHit->m_vPosition);
    AGenericProjectile::HitEntity(a_pHit);
    Reset();
}

void AProjectileBubble::OnHitEntity(TUnk7F15C448Result *a_pHit)
{
    DamageAround(a_pHit->m_vPosition);
    AGenericProjectile::HitEntity(a_pHit);
    Reset();
}
