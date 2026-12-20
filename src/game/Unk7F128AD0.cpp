// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTrigger: the TClass object, GetClass, the functions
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

class APropTrigger {
    TDECLARE_CLASS();

public:
    APropTrigger() __asm__("fn_7F128B40");

    TUINT8 m_aUnk[0x12c];
};

TClass *APropTrigger::GetClass() const { return &ms_oClass; }
TObject *APropTrigger::CreateTObject() { return (TObject *)new APropTrigger(); }
TObject *APropTrigger::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTrigger(); }
void APropTrigger::InitialiseClass() {}
void APropTrigger::DeinitialiseClass() {}
TClass APropTrigger::ms_oClass("APropTrigger", &AInvisibleEntity::ms_oClass, APropTrigger::CreateTObject, APropTrigger::CreateTObjectInPlace,
                       APropTrigger::InitialiseClass, APropTrigger::DeinitialiseClass, 0x10000,
                       sizeof(APropTrigger), 16);
