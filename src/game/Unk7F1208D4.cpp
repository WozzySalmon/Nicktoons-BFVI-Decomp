// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropInteractable: the TClass object, GetClass, the functions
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

class APropInteractable {
    TDECLARE_CLASS();

public:
    APropInteractable() __asm__("fn_7F120944");

    TUINT8 m_aUnk[0x3cc];
};

TClass *APropInteractable::GetClass() const { return &ms_oClass; }
TObject *APropInteractable::CreateTObject() { return (TObject *)new APropInteractable(); }
TObject *APropInteractable::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropInteractable(); }
void APropInteractable::InitialiseClass() {}
void APropInteractable::DeinitialiseClass() {}
TClass APropInteractable::ms_oClass("APropInteractable", &AProp::ms_oClass, APropInteractable::CreateTObject, APropInteractable::CreateTObjectInPlace,
                       APropInteractable::InitialiseClass, APropInteractable::DeinitialiseClass, 0x10000,
                       sizeof(APropInteractable), 16);
