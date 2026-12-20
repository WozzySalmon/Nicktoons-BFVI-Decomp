// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTramp: the TClass object, GetClass, the functions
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

class APropTramp {
    TDECLARE_CLASS();

public:
    APropTramp() __asm__("fn_7F128654");

    TUINT8 m_aUnk[0x15c];
};

TClass *APropTramp::GetClass() const { return &ms_oClass; }
TObject *APropTramp::CreateTObject() { return (TObject *)new APropTramp(); }
TObject *APropTramp::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTramp(); }
void APropTramp::InitialiseClass() {}
void APropTramp::DeinitialiseClass() {}
TClass APropTramp::ms_oClass("APropTramp", &AProp::ms_oClass, APropTramp::CreateTObject, APropTramp::CreateTObjectInPlace,
                       APropTramp::InitialiseClass, APropTramp::DeinitialiseClass, 0x10000,
                       sizeof(APropTramp), 16);
