// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupGeneric: the TClass object, GetClass, the functions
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

class APickupGeneric {
    TDECLARE_CLASS();

public:
    APickupGeneric() __asm__("fn_7F13D968");

    TUINT8 m_aUnk[0x13c];
};

TClass *APickupGeneric::GetClass() const { return &ms_oClass; }
TObject *APickupGeneric::CreateTObject() { return (TObject *)new APickupGeneric(); }
TObject *APickupGeneric::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupGeneric(); }
void APickupGeneric::InitialiseClass() {}
void APickupGeneric::DeinitialiseClass() {}
TClass APickupGeneric::ms_oClass("APickupGeneric", &APickupSolid::ms_oClass, APickupGeneric::CreateTObject, APickupGeneric::CreateTObjectInPlace,
                       APickupGeneric::InitialiseClass, APickupGeneric::DeinitialiseClass, 0x10000,
                       sizeof(APickupGeneric), 16);
