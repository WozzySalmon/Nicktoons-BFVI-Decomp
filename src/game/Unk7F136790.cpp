// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropGenerator: the TClass object, GetClass, the functions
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

class APropGenerator {
    TDECLARE_CLASS();

public:
    APropGenerator() __asm__("fn_7F136800");

    TUINT8 m_aUnk[0x33c];
};

TClass *APropGenerator::GetClass() const { return &ms_oClass; }
TObject *APropGenerator::CreateTObject() { return (TObject *)new APropGenerator(); }
TObject *APropGenerator::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropGenerator(); }
void APropGenerator::InitialiseClass() {}
void APropGenerator::DeinitialiseClass() {}
TClass APropGenerator::ms_oClass("APropGenerator", &AProp::ms_oClass, APropGenerator::CreateTObject, APropGenerator::CreateTObjectInPlace,
                       APropGenerator::InitialiseClass, APropGenerator::DeinitialiseClass, 0x10000,
                       sizeof(APropGenerator), 16);
