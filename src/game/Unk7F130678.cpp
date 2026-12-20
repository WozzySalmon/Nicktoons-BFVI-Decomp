// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTriggerVO: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropTrigger {
public:
    static TClass ms_oClass;
};

class APropTriggerVO {
    TDECLARE_CLASS();

public:
    APropTriggerVO() __asm__("fn_7F1306E8");

    TUINT8 m_aUnk[0x13c];
};

TClass *APropTriggerVO::GetClass() const { return &ms_oClass; }
TObject *APropTriggerVO::CreateTObject() { return (TObject *)new APropTriggerVO(); }
TObject *APropTriggerVO::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTriggerVO(); }
void APropTriggerVO::InitialiseClass() {}
void APropTriggerVO::DeinitialiseClass() {}
TClass APropTriggerVO::ms_oClass("APropTriggerVO", &APropTrigger::ms_oClass, APropTriggerVO::CreateTObject, APropTriggerVO::CreateTObjectInPlace,
                       APropTriggerVO::InitialiseClass, APropTriggerVO::DeinitialiseClass, 0x10000,
                       sizeof(APropTriggerVO), 16);
