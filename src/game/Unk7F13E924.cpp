// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupBonusLevel: the TClass object, GetClass, the functions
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

class APickupBonusLevel {
    TDECLARE_CLASS();

public:
    APickupBonusLevel() __asm__("fn_7F13E994");

    TUINT8 m_aUnk[0x20c];
};

TClass *APickupBonusLevel::GetClass() const { return &ms_oClass; }
TObject *APickupBonusLevel::CreateTObject() { return (TObject *)new APickupBonusLevel(); }
TObject *APickupBonusLevel::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupBonusLevel(); }
void APickupBonusLevel::InitialiseClass() {}
void APickupBonusLevel::DeinitialiseClass() {}
TClass APickupBonusLevel::ms_oClass("APickupBonusLevel", &APickupSolid::ms_oClass, APickupBonusLevel::CreateTObject, APickupBonusLevel::CreateTObjectInPlace,
                       APickupBonusLevel::InitialiseClass, APickupBonusLevel::DeinitialiseClass, 0x10000,
                       sizeof(APickupBonusLevel), 16);
