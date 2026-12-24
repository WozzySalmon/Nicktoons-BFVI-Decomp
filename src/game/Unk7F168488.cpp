// Unit 0x7F168488-0x7F1686A8: AProjectileTurretOoze, the ooze a turret fires.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AProjectileTurretMissile.h"

class AProjectileTurretOoze : public AProjectileTurretMissile {
    TDECLARE_CLASS();

public:
    AProjectileTurretOoze();

    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
};

TClass *AProjectileTurretOoze::GetClass() const { return &ms_oClass; }
TObject *AProjectileTurretOoze::CreateTObject() { return (TObject *)new AProjectileTurretOoze(); }
TObject *AProjectileTurretOoze::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileTurretOoze(); }
void AProjectileTurretOoze::InitialiseClass() {}
void AProjectileTurretOoze::DeinitialiseClass() {}
TClass AProjectileTurretOoze::ms_oClass("AProjectileTurretOoze", &AProjectileTurretMissile::ms_oClass, AProjectileTurretOoze::CreateTObject, AProjectileTurretOoze::CreateTObjectInPlace,
                       AProjectileTurretOoze::InitialiseClass, AProjectileTurretOoze::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileTurretOoze), 16);

AProjectileTurretOoze::AProjectileTurretOoze()
    : AProjectileTurretMissile(14, TNULL, 0.3f)
{
}

void AProjectileTurretOoze::OnHitWorld(TUnk7F15C448Result *a_pHit)
{
    m_fRadius = 0.5f;
    DamageAround(a_pHit->m_vPosition);
    Disappear();
}
