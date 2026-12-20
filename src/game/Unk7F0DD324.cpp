// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATurfGruntMelee: the TClass object, GetClass, the functions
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

class ATurfGruntMelee {
    TDECLARE_CLASS();

public:
    ATurfGruntMelee() __asm__("fn_7F0DD394");

    TUINT8 m_aUnk[0x20c];
};

TClass *ATurfGruntMelee::GetClass() const { return &ms_oClass; }
TObject *ATurfGruntMelee::CreateTObject() { return (TObject *)new ATurfGruntMelee(); }
TObject *ATurfGruntMelee::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATurfGruntMelee(); }
void ATurfGruntMelee::InitialiseClass() {}
void ATurfGruntMelee::DeinitialiseClass() {}
TClass ATurfGruntMelee::ms_oClass("ATurfGruntMelee", &AEnemy::ms_oClass, ATurfGruntMelee::CreateTObject, ATurfGruntMelee::CreateTObjectInPlace,
                       ATurfGruntMelee::InitialiseClass, ATurfGruntMelee::DeinitialiseClass, 0x10000,
                       sizeof(ATurfGruntMelee), 16);
