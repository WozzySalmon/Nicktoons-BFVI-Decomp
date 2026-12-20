// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAIHint: the TClass object, GetClass, the functions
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

class AAIHint {
    TDECLARE_CLASS();

public:
    AAIHint() __asm__("fn_7F145DEC");

    TUINT8 m_aUnk[0xbc];
};

TClass *AAIHint::GetClass() const { return &ms_oClass; }
TObject *AAIHint::CreateTObject() { return (TObject *)new AAIHint(); }
TObject *AAIHint::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAIHint(); }
void AAIHint::InitialiseClass() {}
void AAIHint::DeinitialiseClass() {}
TClass AAIHint::ms_oClass("AAIHint", &AInvisibleEntity::ms_oClass, AAIHint::CreateTObject, AAIHint::CreateTObjectInPlace,
                       AAIHint::InitialiseClass, AAIHint::DeinitialiseClass, 0x0,
                       sizeof(AAIHint), 16);
