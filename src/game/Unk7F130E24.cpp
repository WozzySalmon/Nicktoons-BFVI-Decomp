// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropWalkTo: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class APropTrigger {
public:
    static TClass ms_oClass;
};

class APropWalkTo {
    TDECLARE_CLASS();

public:
    APropWalkTo() __asm__("fn_7F130E94");

    TUINT8 m_aUnk[0x1cc];
};

TClass *APropWalkTo::GetClass() const { return &ms_oClass; }
TObject *APropWalkTo::CreateTObject() { return (TObject *)new APropWalkTo(); }
TObject *APropWalkTo::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropWalkTo(); }
void APropWalkTo::InitialiseClass() {}
void APropWalkTo::DeinitialiseClass() {}
TClass APropWalkTo::ms_oClass("APropWalkTo", &APropTrigger::ms_oClass, APropWalkTo::CreateTObject, APropWalkTo::CreateTObjectInPlace,
                       APropWalkTo::InitialiseClass, APropWalkTo::DeinitialiseClass, 0x10000,
                       sizeof(APropWalkTo), 16);
