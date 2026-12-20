// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropWater: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AInvisibleEntity {
public:
    static TClass ms_oClass;
};

class APropWater {
    TDECLARE_CLASS();

public:
    APropWater() __asm__("fn_7F12CD5C");

    TUINT8 m_aUnk[0xac];
};

TClass *APropWater::GetClass() const { return &ms_oClass; }
TObject *APropWater::CreateTObject() { return (TObject *)new APropWater(); }
TObject *APropWater::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropWater(); }
void APropWater::InitialiseClass() {}
void APropWater::DeinitialiseClass() {}
TClass APropWater::ms_oClass("APropWater", &AInvisibleEntity::ms_oClass, APropWater::CreateTObject, APropWater::CreateTObjectInPlace,
                       APropWater::InitialiseClass, APropWater::DeinitialiseClass, 0x10000,
                       sizeof(APropWater), 16);
