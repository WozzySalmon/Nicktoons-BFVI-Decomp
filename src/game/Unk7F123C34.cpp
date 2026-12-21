// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropPlatform: the TClass object, GetClass, the functions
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

class APropPlatform {
    TDECLARE_CLASS();

public:
    APropPlatform() __asm__("fn_7F123FA4");

    TUINT8 m_aUnk[0x23c];
};

TClass *APropPlatform::GetClass() const { return &ms_oClass; }
TObject *APropPlatform::CreateTObject() { return (TObject *)new APropPlatform(); }
TObject *APropPlatform::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropPlatform(); }
void APropPlatform::InitialiseClass() {}
void APropPlatform::DeinitialiseClass() {}
TClass APropPlatform::ms_oClass("APropPlatform", &AProp::ms_oClass, APropPlatform::CreateTObject, APropPlatform::CreateTObjectInPlace,
                       APropPlatform::InitialiseClass, APropPlatform::DeinitialiseClass, 0x0,
                       sizeof(APropPlatform), 16);
