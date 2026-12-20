// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupAmmo: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupSolid {
public:
    static TClass ms_oClass;
};

class APickupAmmo {
    TDECLARE_CLASS();

public:
    APickupAmmo() __asm__("fn_7F13DC30");

    TUINT8 m_aUnk[0x20c];
};

TClass *APickupAmmo::GetClass() const { return &ms_oClass; }
TObject *APickupAmmo::CreateTObject() { return (TObject *)new APickupAmmo(); }
TObject *APickupAmmo::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupAmmo(); }
void APickupAmmo::InitialiseClass() {}
void APickupAmmo::DeinitialiseClass() {}
TClass APickupAmmo::ms_oClass("APickupAmmo", &APickupSolid::ms_oClass, APickupAmmo::CreateTObject, APickupAmmo::CreateTObjectInPlace,
                       APickupAmmo::InitialiseClass, APickupAmmo::DeinitialiseClass, 0x10000,
                       sizeof(APickupAmmo), 16);
