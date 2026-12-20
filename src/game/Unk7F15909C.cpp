// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileOozeGroundEruption: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectileGroundEruption {
public:
    static TClass ms_oClass;
};

class AProjectileOozeGroundEruption {
    TDECLARE_CLASS();

public:
    AProjectileOozeGroundEruption() __asm__("fn_7F15910C");

    TUINT8 m_aUnk[0x70c];
};

TClass *AProjectileOozeGroundEruption::GetClass() const { return &ms_oClass; }
TObject *AProjectileOozeGroundEruption::CreateTObject() { return (TObject *)new AProjectileOozeGroundEruption(); }
TObject *AProjectileOozeGroundEruption::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileOozeGroundEruption(); }
void AProjectileOozeGroundEruption::InitialiseClass() {}
void AProjectileOozeGroundEruption::DeinitialiseClass() {}
TClass AProjectileOozeGroundEruption::ms_oClass("AProjectileOozeGroundEruption", &AProjectileGroundEruption::ms_oClass, AProjectileOozeGroundEruption::CreateTObject, AProjectileOozeGroundEruption::CreateTObjectInPlace,
                       AProjectileOozeGroundEruption::InitialiseClass, AProjectileOozeGroundEruption::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileOozeGroundEruption), 16);
