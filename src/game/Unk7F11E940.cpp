// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACounter: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseEntity {
public:
    static TClass ms_oClass;
};

class ACounter {
    TDECLARE_CLASS();

public:
    ACounter() __asm__("fn_7F11E9B0");

    TUINT8 m_aUnk[0xcc];
};

TClass *ACounter::GetClass() const { return &ms_oClass; }
TObject *ACounter::CreateTObject() { return (TObject *)new ACounter(); }
TObject *ACounter::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACounter(); }
void ACounter::InitialiseClass() {}
void ACounter::DeinitialiseClass() {}
TClass ACounter::ms_oClass("ACounter", &ABaseEntity::ms_oClass, ACounter::CreateTObject, ACounter::CreateTObjectInPlace,
                       ACounter::InitialiseClass, ACounter::DeinitialiseClass, 0x0,
                       sizeof(ACounter), 16);
