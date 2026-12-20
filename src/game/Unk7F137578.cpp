// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTriggerConstantEnemy: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropTriggerEnemyGroup {
public:
    static TClass ms_oClass;
};

class APropTriggerConstantEnemy {
    TDECLARE_CLASS();

public:
    APropTriggerConstantEnemy() __asm__("fn_7F1375E8");

    TUINT8 m_aUnk[0x28c];
};

TClass *APropTriggerConstantEnemy::GetClass() const { return &ms_oClass; }
TObject *APropTriggerConstantEnemy::CreateTObject() { return (TObject *)new APropTriggerConstantEnemy(); }
TObject *APropTriggerConstantEnemy::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTriggerConstantEnemy(); }
void APropTriggerConstantEnemy::InitialiseClass() {}
void APropTriggerConstantEnemy::DeinitialiseClass() {}
TClass APropTriggerConstantEnemy::ms_oClass("APropTriggerConstantEnemy", &APropTriggerEnemyGroup::ms_oClass, APropTriggerConstantEnemy::CreateTObject, APropTriggerConstantEnemy::CreateTObjectInPlace,
                       APropTriggerConstantEnemy::InitialiseClass, APropTriggerConstantEnemy::DeinitialiseClass, 0x10000,
                       sizeof(APropTriggerConstantEnemy), 16);
