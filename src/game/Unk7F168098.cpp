// Unit 0x7F168098-0x7F1682B8: AProjectileTurretCrystal, the crystal a turret fires.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AProjectileTurretMissile.h"

class AProjectileTurretCrystal : public AProjectileTurretMissile {
    TDECLARE_CLASS();

public:
    AProjectileTurretCrystal();

    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
};

TClass AProjectileTurretCrystal::ms_oClass("AProjectileTurretCrystal", &AProjectileTurretMissile::ms_oClass, AProjectileTurretCrystal::CreateTObject, AProjectileTurretCrystal::CreateTObjectInPlace,
                       AProjectileTurretCrystal::InitialiseClass, AProjectileTurretCrystal::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileTurretCrystal), 16);

TClass *AProjectileTurretCrystal::GetClass() const { return &ms_oClass; }

TObject *AProjectileTurretCrystal::CreateTObject() { return (TObject *)new AProjectileTurretCrystal(); }

TObject *AProjectileTurretCrystal::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileTurretCrystal(); }

void AProjectileTurretCrystal::InitialiseClass() {}

void AProjectileTurretCrystal::DeinitialiseClass() {}

AProjectileTurretCrystal::AProjectileTurretCrystal()
    : AProjectileTurretMissile(15, TNULL, 0.15f)
{
}

void AProjectileTurretCrystal::OnHitWorld(TUnk7F15C448Result *a_pHit)
{
    m_fRadius = 0.5f;
    DamageAround(a_pHit->m_vPosition);
    Disappear();
}
