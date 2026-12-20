// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupSpeedBoost: the TClass object, GetClass, the functions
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

class APickupSpeedBoost {
    TDECLARE_CLASS();

public:
    APickupSpeedBoost() __asm__("fn_7F13F71C");

    TUINT8 m_aUnk[0x20c];
};

TClass *APickupSpeedBoost::GetClass() const { return &ms_oClass; }
TObject *APickupSpeedBoost::CreateTObject() { return (TObject *)new APickupSpeedBoost(); }
TObject *APickupSpeedBoost::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupSpeedBoost(); }
void APickupSpeedBoost::InitialiseClass() {}
void APickupSpeedBoost::DeinitialiseClass() {}
TClass APickupSpeedBoost::ms_oClass("APickupSpeedBoost", &APickupSolid::ms_oClass, APickupSpeedBoost::CreateTObject, APickupSpeedBoost::CreateTObjectInPlace,
                       APickupSpeedBoost::InitialiseClass, APickupSpeedBoost::DeinitialiseClass, 0x10000,
                       sizeof(APickupSpeedBoost), 16);
