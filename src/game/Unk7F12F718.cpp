// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropLever: the TClass object, GetClass, the functions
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

class APropLever {
    TDECLARE_CLASS();

public:
    APropLever() __asm__("fn_7F12F788");

    TUINT8 m_aUnk[0x15c];
};

TClass *APropLever::GetClass() const { return &ms_oClass; }
TObject *APropLever::CreateTObject() { return (TObject *)new APropLever(); }
TObject *APropLever::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropLever(); }
void APropLever::InitialiseClass() {}
void APropLever::DeinitialiseClass() {}
TClass APropLever::ms_oClass("APropLever", &AProp::ms_oClass, APropLever::CreateTObject, APropLever::CreateTObjectInPlace,
                       APropLever::InitialiseClass, APropLever::DeinitialiseClass, 0x0,
                       sizeof(APropLever), 16);
