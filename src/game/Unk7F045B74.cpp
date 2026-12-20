// Stub written by tools/gen_class_stubs.py: only the registration of
// class AArtMenuState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseMenuState {
public:
    static TClass ms_oClass;
};

class AArtMenuState {
    TDECLARE_CLASS();

public:
    AArtMenuState() __asm__("fn_7F046CF4");

    TUINT8 m_aUnk[0x1678];
};

TClass *AArtMenuState::GetClass() const { return &ms_oClass; }
TObject *AArtMenuState::CreateTObject() { return (TObject *)new AArtMenuState(); }
TObject *AArtMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AArtMenuState(); }
void AArtMenuState::InitialiseClass() {}
void AArtMenuState::DeinitialiseClass() {}
TClass AArtMenuState::ms_oClass("AArtMenuState", &ABaseMenuState::ms_oClass, AArtMenuState::CreateTObject, AArtMenuState::CreateTObjectInPlace,
                       AArtMenuState::InitialiseClass, AArtMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AArtMenuState), 4);
