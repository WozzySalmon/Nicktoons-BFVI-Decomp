// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASavageCabbage: the TClass object, GetClass, the functions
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

class ASavageCabbage {
    TDECLARE_CLASS();

public:
    ASavageCabbage() __asm__("fn_7F0F2464");

    TUINT8 m_aUnk[0x5cc];
};

TClass *ASavageCabbage::GetClass() const { return &ms_oClass; }
TObject *ASavageCabbage::CreateTObject() { return (TObject *)new ASavageCabbage(); }
TObject *ASavageCabbage::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASavageCabbage(); }
void ASavageCabbage::InitialiseClass() {}
void ASavageCabbage::DeinitialiseClass() {}
TClass ASavageCabbage::ms_oClass("ASavageCabbage", &ABaseEntity::ms_oClass, ASavageCabbage::CreateTObject, ASavageCabbage::CreateTObjectInPlace,
                       ASavageCabbage::InitialiseClass, ASavageCabbage::DeinitialiseClass, 0x10000,
                       sizeof(ASavageCabbage), 16);
