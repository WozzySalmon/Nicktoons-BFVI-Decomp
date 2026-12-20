// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCatapult: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProp {
public:
    static TClass ms_oClass;
};

class APropCatapult {
    TDECLARE_CLASS();

public:
    APropCatapult() __asm__("fn_7F11C8F8");

    TUINT8 m_aUnk[0x36c];
};

TClass *APropCatapult::GetClass() const { return &ms_oClass; }
TObject *APropCatapult::CreateTObject() { return (TObject *)new APropCatapult(); }
TObject *APropCatapult::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCatapult(); }
void APropCatapult::InitialiseClass() {}
void APropCatapult::DeinitialiseClass() {}
TClass APropCatapult::ms_oClass("APropCatapult", &AProp::ms_oClass, APropCatapult::CreateTObject, APropCatapult::CreateTObjectInPlace,
                       APropCatapult::InitialiseClass, APropCatapult::DeinitialiseClass, 0x10000,
                       sizeof(APropCatapult), 16);
