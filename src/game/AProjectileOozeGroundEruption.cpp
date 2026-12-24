// Registers class AProjectileOozeGroundEruption.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AProjectileGroundEruption.h"

class AProjectileOozeGroundEruption : public AProjectileGroundEruption {
    TDECLARE_CLASS();

public:
    AProjectileOozeGroundEruption();
};

TClass *AProjectileOozeGroundEruption::GetClass() const { return &ms_oClass; }
TObject *AProjectileOozeGroundEruption::CreateTObject() { return (TObject *)new AProjectileOozeGroundEruption(); }
TObject *AProjectileOozeGroundEruption::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileOozeGroundEruption(); }
void AProjectileOozeGroundEruption::InitialiseClass() {}
void AProjectileOozeGroundEruption::DeinitialiseClass() {}
TClass AProjectileOozeGroundEruption::ms_oClass("AProjectileOozeGroundEruption", &AProjectileGroundEruption::ms_oClass, AProjectileOozeGroundEruption::CreateTObject, AProjectileOozeGroundEruption::CreateTObjectInPlace,
                       AProjectileOozeGroundEruption::InitialiseClass, AProjectileOozeGroundEruption::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileOozeGroundEruption), 16);

AProjectileOozeGroundEruption::AProjectileOozeGroundEruption()
    : AProjectileGroundEruption("FXC_TurfGruntMelee", 19)
{
}
