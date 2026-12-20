// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATurretBob: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AVisibleEntity {
public:
    static TClass ms_oClass;
};

class ATurretBob {
    TDECLARE_CLASS();

public:
    ATurretBob() __asm__("fn_7F119000");

    TUINT8 m_aUnk[0x13c];
};

TClass *ATurretBob::GetClass() const { return &ms_oClass; }
TObject *ATurretBob::CreateTObject() { return (TObject *)new ATurretBob(); }
TObject *ATurretBob::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATurretBob(); }
void ATurretBob::InitialiseClass() {}
void ATurretBob::DeinitialiseClass() {}
TClass ATurretBob::ms_oClass("ATurretBob", &AVisibleEntity::ms_oClass, ATurretBob::CreateTObject, ATurretBob::CreateTObjectInPlace,
                       ATurretBob::InitialiseClass, ATurretBob::DeinitialiseClass, 0x10000,
                       sizeof(ATurretBob), 16);
