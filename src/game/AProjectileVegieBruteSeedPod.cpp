// Registers class AProjectileVegieBruteSeedPod.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AProjectileSeedPod.h"

class AProjectileVegieBruteSeedPod : public AProjectileSeedPod {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileVegieBruteSeedPod();

    AProjectileVegieBruteSeedPod();
};

TClass *AProjectileVegieBruteSeedPod::GetClass() const { return &ms_oClass; }
TObject *AProjectileVegieBruteSeedPod::CreateTObject() { return (TObject *)new AProjectileVegieBruteSeedPod(); }
TObject *AProjectileVegieBruteSeedPod::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileVegieBruteSeedPod(); }
void AProjectileVegieBruteSeedPod::InitialiseClass() {}
void AProjectileVegieBruteSeedPod::DeinitialiseClass() {}
TClass AProjectileVegieBruteSeedPod::ms_oClass("AProjectileVegieBruteSeedPod", &AProjectileSeedPod::ms_oClass, AProjectileVegieBruteSeedPod::CreateTObject, AProjectileVegieBruteSeedPod::CreateTObjectInPlace,
                       AProjectileVegieBruteSeedPod::InitialiseClass, AProjectileVegieBruteSeedPod::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileVegieBruteSeedPod), 16);

AProjectileVegieBruteSeedPod::AProjectileVegieBruteSeedPod() : AProjectileSeedPod(0x14) {}

AProjectileVegieBruteSeedPod::~AProjectileVegieBruteSeedPod() {}
