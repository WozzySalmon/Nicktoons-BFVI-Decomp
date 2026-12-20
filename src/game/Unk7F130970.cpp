// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropFX: the TClass object, GetClass, the functions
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

class APropFX {
    TDECLARE_CLASS();

public:
    APropFX() __asm__("fn_7F1309E0");

    TUINT8 m_aUnk[0x18c];
};

TClass *APropFX::GetClass() const { return &ms_oClass; }
TObject *APropFX::CreateTObject() { return (TObject *)new APropFX(); }
TObject *APropFX::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropFX(); }
void APropFX::InitialiseClass() {}
void APropFX::DeinitialiseClass() {}
TClass APropFX::ms_oClass("APropFX", &AInvisibleEntity::ms_oClass, APropFX::CreateTObject, APropFX::CreateTObjectInPlace,
                       APropFX::InitialiseClass, APropFX::DeinitialiseClass, 0x10000,
                       sizeof(APropFX), 16);
