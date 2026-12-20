// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropFXSurface: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AInvisibleEntity {
public:
    static TClass ms_oClass;
};

class APropFXSurface {
    TDECLARE_CLASS();

public:
    APropFXSurface() __asm__("fn_7F13561C");

    TUINT8 m_aUnk[0x14bc];
};

TClass *APropFXSurface::GetClass() const { return &ms_oClass; }
TObject *APropFXSurface::CreateTObject() { return (TObject *)new APropFXSurface(); }
TObject *APropFXSurface::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropFXSurface(); }
void APropFXSurface::InitialiseClass() {}
void APropFXSurface::DeinitialiseClass() {}
TClass APropFXSurface::ms_oClass("APropFXSurface", &AInvisibleEntity::ms_oClass, APropFXSurface::CreateTObject, APropFXSurface::CreateTObjectInPlace,
                       APropFXSurface::InitialiseClass, APropFXSurface::DeinitialiseClass, 0x10000,
                       sizeof(APropFXSurface), 16);
