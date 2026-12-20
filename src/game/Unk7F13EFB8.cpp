// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupBonusLevelTime: the TClass object, GetClass, the functions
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

class APickupBonusLevelTime {
    TDECLARE_CLASS();

public:
    APickupBonusLevelTime() __asm__("fn_7F13F028");

    TUINT8 m_aUnk[0x21c];
};

TClass *APickupBonusLevelTime::GetClass() const { return &ms_oClass; }
TObject *APickupBonusLevelTime::CreateTObject() { return (TObject *)new APickupBonusLevelTime(); }
TObject *APickupBonusLevelTime::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupBonusLevelTime(); }
void APickupBonusLevelTime::InitialiseClass() {}
void APickupBonusLevelTime::DeinitialiseClass() {}
TClass APickupBonusLevelTime::ms_oClass("APickupBonusLevelTime", &APickupSolid::ms_oClass, APickupBonusLevelTime::CreateTObject, APickupBonusLevelTime::CreateTObjectInPlace,
                       APickupBonusLevelTime::InitialiseClass, APickupBonusLevelTime::DeinitialiseClass, 0x10000,
                       sizeof(APickupBonusLevelTime), 16);
