// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropHint: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AProp {
public:
    static TClass ms_oClass;
};

class APropHint {
    TDECLARE_CLASS();

public:
    APropHint() __asm__("fn_7F1332A4");

    TUINT8 m_aUnk[0x1cc];
};

TClass *APropHint::GetClass() const { return &ms_oClass; }
TObject *APropHint::CreateTObject() { return (TObject *)new APropHint(); }
TObject *APropHint::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropHint(); }
void APropHint::InitialiseClass() {}
void APropHint::DeinitialiseClass() {}
TClass APropHint::ms_oClass("APropHint", &AProp::ms_oClass, APropHint::CreateTObject, APropHint::CreateTObjectInPlace,
                       APropHint::InitialiseClass, APropHint::DeinitialiseClass, 0x10000,
                       sizeof(APropHint), 16);
