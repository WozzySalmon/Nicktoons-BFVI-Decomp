// Registers class AProjectileOozeSpit.
#include <new>
#include "toshi/TObject.h"
#include "game/AGenericProjectile.h"

class AProjectileOozeSpit : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileOozeSpit();

    AProjectileOozeSpit() __asm__("fn_7F167D98");

};

TClass AProjectileOozeSpit::ms_oClass("AProjectileOozeSpit", &AGenericProjectile::ms_oClass, AProjectileOozeSpit::CreateTObject, AProjectileOozeSpit::CreateTObjectInPlace,
                       AProjectileOozeSpit::InitialiseClass, AProjectileOozeSpit::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileOozeSpit), 16);

TClass *AProjectileOozeSpit::GetClass() const { return &ms_oClass; }

TObject *AProjectileOozeSpit::CreateTObject() { return (TObject *)new AProjectileOozeSpit(); }

TObject *AProjectileOozeSpit::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileOozeSpit(); }

void AProjectileOozeSpit::InitialiseClass() {}

void AProjectileOozeSpit::DeinitialiseClass() {}

AProjectileOozeSpit::~AProjectileOozeSpit() {}
