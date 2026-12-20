// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropDeathZone: the TClass object, GetClass, the functions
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

class APropDeathZone {
    TDECLARE_CLASS();

public:
    APropDeathZone() __asm__("fn_7F11F3D0");

    TUINT8 m_aUnk[0xcc];
};

TClass *APropDeathZone::GetClass() const { return &ms_oClass; }
TObject *APropDeathZone::CreateTObject() { return (TObject *)new APropDeathZone(); }
TObject *APropDeathZone::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDeathZone(); }
void APropDeathZone::InitialiseClass() {}
void APropDeathZone::DeinitialiseClass() {}
TClass APropDeathZone::ms_oClass("APropDeathZone", &AInvisibleEntity::ms_oClass, APropDeathZone::CreateTObject, APropDeathZone::CreateTObjectInPlace,
                       APropDeathZone::InitialiseClass, APropDeathZone::DeinitialiseClass, 0x10000,
                       sizeof(APropDeathZone), 16);
