// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCoconuke: the TClass object, GetClass, the functions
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

class APropCoconuke {
    TDECLARE_CLASS();

public:
    APropCoconuke() __asm__("fn_7F138770");

    TUINT8 m_aUnk[0x25c];
};

TClass *APropCoconuke::GetClass() const { return &ms_oClass; }
TObject *APropCoconuke::CreateTObject() { return (TObject *)new APropCoconuke(); }
TObject *APropCoconuke::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCoconuke(); }
void APropCoconuke::InitialiseClass() {}
void APropCoconuke::DeinitialiseClass() {}
TClass APropCoconuke::ms_oClass("APropCoconuke", &AProp::ms_oClass, APropCoconuke::CreateTObject, APropCoconuke::CreateTObjectInPlace,
                       APropCoconuke::InitialiseClass, APropCoconuke::DeinitialiseClass, 0x10000,
                       sizeof(APropCoconuke), 16);
