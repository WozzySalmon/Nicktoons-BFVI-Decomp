// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupParrotFeather: the TClass object, GetClass, the functions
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

class APickupParrotFeather {
    TDECLARE_CLASS();

public:
    APickupParrotFeather() __asm__("fn_7F13CE8C");

    TUINT8 m_aUnk[0x17c];
};

TClass *APickupParrotFeather::GetClass() const { return &ms_oClass; }
TObject *APickupParrotFeather::CreateTObject() { return (TObject *)new APickupParrotFeather(); }
TObject *APickupParrotFeather::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupParrotFeather(); }
void APickupParrotFeather::InitialiseClass() {}
void APickupParrotFeather::DeinitialiseClass() {}
TClass APickupParrotFeather::ms_oClass("APickupParrotFeather", &APickupSolid::ms_oClass, APickupParrotFeather::CreateTObject, APickupParrotFeather::CreateTObjectInPlace,
                       APickupParrotFeather::InitialiseClass, APickupParrotFeather::DeinitialiseClass, 0x10000,
                       sizeof(APickupParrotFeather), 16);
