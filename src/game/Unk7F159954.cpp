// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileSavageCabbage: the TClass object, GetClass, the functions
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

class AProjectileSavageCabbage {
    TDECLARE_CLASS();

public:
    AProjectileSavageCabbage() __asm__("fn_7F1599C4");

    TUINT8 m_aUnk[0x2fc];
};

TClass *AProjectileSavageCabbage::GetClass() const { return &ms_oClass; }
TObject *AProjectileSavageCabbage::CreateTObject() { return (TObject *)new AProjectileSavageCabbage(); }
TObject *AProjectileSavageCabbage::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileSavageCabbage(); }
void AProjectileSavageCabbage::InitialiseClass() {}
void AProjectileSavageCabbage::DeinitialiseClass() {}
TClass AProjectileSavageCabbage::ms_oClass("AProjectileSavageCabbage", &AGenericProjectile::ms_oClass, AProjectileSavageCabbage::CreateTObject, AProjectileSavageCabbage::CreateTObjectInPlace,
                       AProjectileSavageCabbage::InitialiseClass, AProjectileSavageCabbage::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileSavageCabbage), 16);
