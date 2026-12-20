// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTriggerEnemyGroup: the TClass object, GetClass, the functions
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

class APropTriggerEnemyGroup {
    TDECLARE_CLASS();

public:
    APropTriggerEnemyGroup() __asm__("fn_7F1294F0");

    TUINT8 m_aUnk[0x22c];
};

TClass *APropTriggerEnemyGroup::GetClass() const { return &ms_oClass; }
TObject *APropTriggerEnemyGroup::CreateTObject() { return (TObject *)new APropTriggerEnemyGroup(); }
TObject *APropTriggerEnemyGroup::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTriggerEnemyGroup(); }
void APropTriggerEnemyGroup::InitialiseClass() {}
void APropTriggerEnemyGroup::DeinitialiseClass() {}
TClass APropTriggerEnemyGroup::ms_oClass("APropTriggerEnemyGroup", &APropTrigger::ms_oClass, APropTriggerEnemyGroup::CreateTObject, APropTriggerEnemyGroup::CreateTObjectInPlace,
                       APropTriggerEnemyGroup::InitialiseClass, APropTriggerEnemyGroup::DeinitialiseClass, 0x10000,
                       sizeof(APropTriggerEnemyGroup), 16);
