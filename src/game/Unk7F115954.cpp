// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandy: the TClass object, GetClass, the functions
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

class ASandy {
    TDECLARE_CLASS();

public:
    ASandy() __asm__("fn_7F1159C4");

    TUINT8 m_aUnk[0x4fc];
};

TClass *ASandy::GetClass() const { return &ms_oClass; }
TObject *ASandy::CreateTObject() { return (TObject *)new ASandy(); }
TObject *ASandy::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandy(); }
void ASandy::InitialiseClass() {}
void ASandy::DeinitialiseClass() {}
TClass ASandy::ms_oClass("ASandy", &APlayerEntity::ms_oClass, ASandy::CreateTObject, ASandy::CreateTObjectInPlace,
                       ASandy::InitialiseClass, ASandy::DeinitialiseClass, 0x10000,
                       sizeof(ASandy), 16);
