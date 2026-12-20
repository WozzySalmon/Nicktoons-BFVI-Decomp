// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropStamper2: the TClass object, GetClass, the functions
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

class APropStamper2 {
    TDECLARE_CLASS();

public:
    APropStamper2() __asm__("fn_7F131B6C");

    TUINT8 m_aUnk[0x1cc];
};

TClass *APropStamper2::GetClass() const { return &ms_oClass; }
TObject *APropStamper2::CreateTObject() { return (TObject *)new APropStamper2(); }
TObject *APropStamper2::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropStamper2(); }
void APropStamper2::InitialiseClass() {}
void APropStamper2::DeinitialiseClass() {}
TClass APropStamper2::ms_oClass("APropStamper2", &AProp::ms_oClass, APropStamper2::CreateTObject, APropStamper2::CreateTObjectInPlace,
                       APropStamper2::InitialiseClass, APropStamper2::DeinitialiseClass, 0x10000,
                       sizeof(APropStamper2), 16);
