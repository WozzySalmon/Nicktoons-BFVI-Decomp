// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupSamPowerSuit: the TClass object, GetClass, the functions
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

class APickupSamPowerSuit {
    TDECLARE_CLASS();

public:
    APickupSamPowerSuit() __asm__("fn_7F140B3C");

    TUINT8 m_aUnk[0x13c];
};

TClass *APickupSamPowerSuit::GetClass() const { return &ms_oClass; }
TObject *APickupSamPowerSuit::CreateTObject() { return (TObject *)new APickupSamPowerSuit(); }
TObject *APickupSamPowerSuit::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupSamPowerSuit(); }
void APickupSamPowerSuit::InitialiseClass() {}
void APickupSamPowerSuit::DeinitialiseClass() {}
TClass APickupSamPowerSuit::ms_oClass("APickupSamPowerSuit", &APickupSolid::ms_oClass, APickupSamPowerSuit::CreateTObject, APickupSamPowerSuit::CreateTObjectInPlace,
                       APickupSamPowerSuit::InitialiseClass, APickupSamPowerSuit::DeinitialiseClass, 0x10000,
                       sizeof(APickupSamPowerSuit), 16);
