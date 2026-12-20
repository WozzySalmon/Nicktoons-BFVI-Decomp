// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupParrotFeatherGolden: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupParrotFeather {
public:
    static TClass ms_oClass;
};

class APickupParrotFeatherGolden {
    TDECLARE_CLASS();

public:
    APickupParrotFeatherGolden() __asm__("fn_7F13D72C");

    TUINT8 m_aUnk[0x17c];
};

TClass *APickupParrotFeatherGolden::GetClass() const { return &ms_oClass; }
TObject *APickupParrotFeatherGolden::CreateTObject() { return (TObject *)new APickupParrotFeatherGolden(); }
TObject *APickupParrotFeatherGolden::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupParrotFeatherGolden(); }
void APickupParrotFeatherGolden::InitialiseClass() {}
void APickupParrotFeatherGolden::DeinitialiseClass() {}
TClass APickupParrotFeatherGolden::ms_oClass("APickupParrotFeatherGolden", &APickupParrotFeather::ms_oClass, APickupParrotFeatherGolden::CreateTObject, APickupParrotFeatherGolden::CreateTObjectInPlace,
                       APickupParrotFeatherGolden::InitialiseClass, APickupParrotFeatherGolden::DeinitialiseClass, 0x10000,
                       sizeof(APickupParrotFeatherGolden), 16);
