// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParrot: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProp {
public:
    static TClass ms_oClass;
};

class AParrot {
    TDECLARE_CLASS();

public:
    AParrot() __asm__("fn_7F1439BC");

    TUINT8 m_aUnk[0x16c];
};

TClass *AParrot::GetClass() const { return &ms_oClass; }
TObject *AParrot::CreateTObject() { return (TObject *)new AParrot(); }
TObject *AParrot::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParrot(); }
void AParrot::InitialiseClass() {}
void AParrot::DeinitialiseClass() {}
TClass AParrot::ms_oClass("AParrot", &AProp::ms_oClass, AParrot::CreateTObject, AParrot::CreateTObjectInPlace,
                       AParrot::InitialiseClass, AParrot::DeinitialiseClass, 0x10000,
                       sizeof(AParrot), 16);
