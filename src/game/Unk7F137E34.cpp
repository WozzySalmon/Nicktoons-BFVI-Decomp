// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropBonusLevelFinish: the TClass object, GetClass, the functions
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

class APropBonusLevelFinish {
    TDECLARE_CLASS();

public:
    APropBonusLevelFinish() __asm__("fn_7F137EA4");

    TUINT8 m_aUnk[0xbc];
};

TClass *APropBonusLevelFinish::GetClass() const { return &ms_oClass; }
TObject *APropBonusLevelFinish::CreateTObject() { return (TObject *)new APropBonusLevelFinish(); }
TObject *APropBonusLevelFinish::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropBonusLevelFinish(); }
void APropBonusLevelFinish::InitialiseClass() {}
void APropBonusLevelFinish::DeinitialiseClass() {}
TClass APropBonusLevelFinish::ms_oClass("APropBonusLevelFinish", &AInvisibleEntity::ms_oClass, APropBonusLevelFinish::CreateTObject, APropBonusLevelFinish::CreateTObjectInPlace,
                       APropBonusLevelFinish::InitialiseClass, APropBonusLevelFinish::DeinitialiseClass, 0x10000,
                       sizeof(APropBonusLevelFinish), 16);
