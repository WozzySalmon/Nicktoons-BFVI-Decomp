// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADamnBird: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy {
public:
    static TClass ms_oClass;
};

class ADamnBird {
    TDECLARE_CLASS();

public:
    ADamnBird() __asm__("fn_7F0E66D4");

    TUINT8 m_aUnk[0x1fc];
};

TClass *ADamnBird::GetClass() const { return &ms_oClass; }
TObject *ADamnBird::CreateTObject() { return (TObject *)new ADamnBird(); }
TObject *ADamnBird::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADamnBird(); }
void ADamnBird::InitialiseClass() {}
void ADamnBird::DeinitialiseClass() {}
TClass ADamnBird::ms_oClass("ADamnBird", &AEnemy::ms_oClass, ADamnBird::CreateTObject, ADamnBird::CreateTObjectInPlace,
                       ADamnBird::InitialiseClass, ADamnBird::DeinitialiseClass, 0x10000,
                       sizeof(ADamnBird), 16);
