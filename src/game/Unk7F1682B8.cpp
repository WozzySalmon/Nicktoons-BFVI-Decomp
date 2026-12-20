// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileTurretFish: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectileTurretMissile {
public:
    static TClass ms_oClass;
};

class AProjectileTurretFish {
    TDECLARE_CLASS();

public:
    AProjectileTurretFish() __asm__("fn_7F168328");

    TUINT8 m_aUnk[0x2ec];
};

TClass *AProjectileTurretFish::GetClass() const { return &ms_oClass; }
TObject *AProjectileTurretFish::CreateTObject() { return (TObject *)new AProjectileTurretFish(); }
TObject *AProjectileTurretFish::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileTurretFish(); }
void AProjectileTurretFish::InitialiseClass() {}
void AProjectileTurretFish::DeinitialiseClass() {}
TClass AProjectileTurretFish::ms_oClass("AProjectileTurretFish", &AProjectileTurretMissile::ms_oClass, AProjectileTurretFish::CreateTObject, AProjectileTurretFish::CreateTObjectInPlace,
                       AProjectileTurretFish::InitialiseClass, AProjectileTurretFish::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileTurretFish), 16);
