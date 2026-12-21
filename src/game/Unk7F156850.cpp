// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileCoconutNuke: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AGenericProjectile {
public:
    static TClass ms_oClass;
};

class AProjectileCoconutNuke {
    TDECLARE_CLASS();

public:
    AProjectileCoconutNuke() __asm__("fn_7F1568C0");

    TUINT8 m_aUnk[0x2ec];
};

TClass *AProjectileCoconutNuke::GetClass() const { return &ms_oClass; }
TObject *AProjectileCoconutNuke::CreateTObject() { return (TObject *)new AProjectileCoconutNuke(); }
TObject *AProjectileCoconutNuke::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileCoconutNuke(); }
void AProjectileCoconutNuke::InitialiseClass() {}
void AProjectileCoconutNuke::DeinitialiseClass() {}
TClass AProjectileCoconutNuke::ms_oClass("AProjectileCoconutNuke", &AGenericProjectile::ms_oClass, AProjectileCoconutNuke::CreateTObject, AProjectileCoconutNuke::CreateTObjectInPlace,
                       AProjectileCoconutNuke::InitialiseClass, AProjectileCoconutNuke::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileCoconutNuke), 16);
