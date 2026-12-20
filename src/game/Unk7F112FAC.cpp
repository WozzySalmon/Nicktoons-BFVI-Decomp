// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABob: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity {
public:
    static TClass ms_oClass;
};

class ABob {
    TDECLARE_CLASS();

public:
    ABob() __asm__("fn_7F11301C");

    TUINT8 m_aUnk[0x4fc];
};

TClass *ABob::GetClass() const { return &ms_oClass; }
TObject *ABob::CreateTObject() { return (TObject *)new ABob(); }
TObject *ABob::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABob(); }
void ABob::InitialiseClass() {}
void ABob::DeinitialiseClass() {}
TClass ABob::ms_oClass("ABob", &APlayerEntity::ms_oClass, ABob::CreateTObject, ABob::CreateTObjectInPlace,
                       ABob::InitialiseClass, ABob::DeinitialiseClass, 0x0,
                       sizeof(ABob), 16);
