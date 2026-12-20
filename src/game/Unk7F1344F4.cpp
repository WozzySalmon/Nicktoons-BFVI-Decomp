// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropDecoration: the TClass object, GetClass, the functions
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

class APropDecoration {
    TDECLARE_CLASS();

public:
    APropDecoration() __asm__("fn_7F134564");

    TUINT8 m_aUnk[0x14c];
};

TClass *APropDecoration::GetClass() const { return &ms_oClass; }
TObject *APropDecoration::CreateTObject() { return (TObject *)new APropDecoration(); }
TObject *APropDecoration::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDecoration(); }
void APropDecoration::InitialiseClass() {}
void APropDecoration::DeinitialiseClass() {}
TClass APropDecoration::ms_oClass("APropDecoration", &AProp::ms_oClass, APropDecoration::CreateTObject, APropDecoration::CreateTObjectInPlace,
                       APropDecoration::InitialiseClass, APropDecoration::DeinitialiseClass, 0x10000,
                       sizeof(APropDecoration), 16);
