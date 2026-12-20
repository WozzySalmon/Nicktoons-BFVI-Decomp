// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSwitchPressure: the TClass object, GetClass, the functions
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

class APropSwitchPressure {
    TDECLARE_CLASS();

public:
    APropSwitchPressure() __asm__("fn_7F1279D4");

    TUINT8 m_aUnk[0x16c];
};

TClass *APropSwitchPressure::GetClass() const { return &ms_oClass; }
TObject *APropSwitchPressure::CreateTObject() { return (TObject *)new APropSwitchPressure(); }
TObject *APropSwitchPressure::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropSwitchPressure(); }
void APropSwitchPressure::InitialiseClass() {}
void APropSwitchPressure::DeinitialiseClass() {}
TClass APropSwitchPressure::ms_oClass("APropSwitchPressure", &AProp::ms_oClass, APropSwitchPressure::CreateTObject, APropSwitchPressure::CreateTObjectInPlace,
                       APropSwitchPressure::InitialiseClass, APropSwitchPressure::DeinitialiseClass, 0x10000,
                       sizeof(APropSwitchPressure), 16);
