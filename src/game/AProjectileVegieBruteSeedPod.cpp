// Registers class AProjectileVegieBruteSeedPod.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AProjectileSeedPod.h"
#include "game/AProjectileVegieBruteSeedPod.h"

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
