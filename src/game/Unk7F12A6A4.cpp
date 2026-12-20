// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTurret: the TClass object, GetClass, the functions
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

class APropTurret {
    TDECLARE_CLASS();

public:
    APropTurret() __asm__("fn_7F12A714");

    TUINT8 m_aUnk[0x22c];
};

TClass *APropTurret::GetClass() const { return &ms_oClass; }
TObject *APropTurret::CreateTObject() { return (TObject *)new APropTurret(); }
TObject *APropTurret::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTurret(); }
void APropTurret::InitialiseClass() {}
void APropTurret::DeinitialiseClass() {}
TClass APropTurret::ms_oClass("APropTurret", &AProp::ms_oClass, APropTurret::CreateTObject, APropTurret::CreateTObjectInPlace,
                       APropTurret::InitialiseClass, APropTurret::DeinitialiseClass, 0x10000,
                       sizeof(APropTurret), 16);
