// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropWindZone: the TClass object, GetClass, the functions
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

class APropWindZone {
    TDECLARE_CLASS();

public:
    APropWindZone() __asm__("fn_7F12D104");

    TUINT8 m_aUnk[0xcc];
};

TClass *APropWindZone::GetClass() const { return &ms_oClass; }
TObject *APropWindZone::CreateTObject() { return (TObject *)new APropWindZone(); }
TObject *APropWindZone::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropWindZone(); }
void APropWindZone::InitialiseClass() {}
void APropWindZone::DeinitialiseClass() {}
TClass APropWindZone::ms_oClass("APropWindZone", &AInvisibleEntity::ms_oClass, APropWindZone::CreateTObject, APropWindZone::CreateTObjectInPlace,
                       APropWindZone::InitialiseClass, APropWindZone::DeinitialiseClass, 0x10000,
                       sizeof(APropWindZone), 16);
