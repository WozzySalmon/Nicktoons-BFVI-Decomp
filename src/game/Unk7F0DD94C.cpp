// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATurfMonster: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropPlatform {
public:
    static TClass ms_oClass;
};

class ATurfMonster {
    TDECLARE_CLASS();

public:
    ATurfMonster() __asm__("fn_7F0DDDB8");

    TUINT8 m_aUnk[0x24c];
};

TClass *ATurfMonster::GetClass() const { return &ms_oClass; }
TObject *ATurfMonster::CreateTObject() { return (TObject *)new ATurfMonster(); }
TObject *ATurfMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATurfMonster(); }
void ATurfMonster::InitialiseClass() {}
void ATurfMonster::DeinitialiseClass() {}
TClass ATurfMonster::ms_oClass("ATurfMonster", &APropPlatform::ms_oClass, ATurfMonster::CreateTObject, ATurfMonster::CreateTObjectInPlace,
                       ATurfMonster::InitialiseClass, ATurfMonster::DeinitialiseClass, 0x10000,
                       sizeof(ATurfMonster), 16);
