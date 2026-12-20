// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupHealth: the TClass object, GetClass, the functions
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

class APickupHealth {
    TDECLARE_CLASS();

public:
    APickupHealth() __asm__("fn_7F13E2D0");

    TUINT8 m_aUnk[0x20c];
};

TClass *APickupHealth::GetClass() const { return &ms_oClass; }
TObject *APickupHealth::CreateTObject() { return (TObject *)new APickupHealth(); }
TObject *APickupHealth::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupHealth(); }
void APickupHealth::InitialiseClass() {}
void APickupHealth::DeinitialiseClass() {}
TClass APickupHealth::ms_oClass("APickupHealth", &APickupSolid::ms_oClass, APickupHealth::CreateTObject, APickupHealth::CreateTObjectInPlace,
                       APickupHealth::InitialiseClass, APickupHealth::DeinitialiseClass, 0x10000,
                       sizeof(APickupHealth), 16);
