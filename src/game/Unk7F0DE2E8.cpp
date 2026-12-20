// Stub written by tools/gen_class_stubs.py: only the registration of
// class ARockMonster: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    static TClass ms_oClass;
};

class ARockMonster : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~ARockMonster() {};

    ARockMonster() __asm__("fn_7F0DE358");

    TUINT8 m_aUnk[0x20c];
};

TClass *ARockMonster::GetClass() const { return &ms_oClass; }
TObject *ARockMonster::CreateTObject() { return (TObject *)new ARockMonster(); }
TObject *ARockMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ARockMonster(); }
void ARockMonster::InitialiseClass() {}
void ARockMonster::DeinitialiseClass() {}
TClass ARockMonster::ms_oClass("ARockMonster", &AEnemy::ms_oClass, ARockMonster::CreateTObject, ARockMonster::CreateTObjectInPlace,
                       ARockMonster::InitialiseClass, ARockMonster::DeinitialiseClass, 0x10000,
                       sizeof(ARockMonster), 16);
