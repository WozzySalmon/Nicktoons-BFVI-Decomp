// Registers class AProjectileTurretFish.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AProjectileTurretMissile.h"

class AProjectileTurretFish : public AProjectileTurretMissile {
    TDECLARE_CLASS();

public:
    AProjectileTurretFish();
};

TClass *AProjectileTurretFish::GetClass() const { return &ms_oClass; }
TObject *AProjectileTurretFish::CreateTObject() { return (TObject *)new AProjectileTurretFish(); }
TObject *AProjectileTurretFish::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileTurretFish(); }
void AProjectileTurretFish::InitialiseClass() {}
void AProjectileTurretFish::DeinitialiseClass() {}
TClass AProjectileTurretFish::ms_oClass("AProjectileTurretFish", &AProjectileTurretMissile::ms_oClass, AProjectileTurretFish::CreateTObject, AProjectileTurretFish::CreateTObjectInPlace,
                       AProjectileTurretFish::InitialiseClass, AProjectileTurretFish::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileTurretFish), 16);

AProjectileTurretFish::AProjectileTurretFish()
    : AProjectileTurretMissile(0xd, "fishfood.trb", 0.15f)
{
}
