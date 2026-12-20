// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACollectiblesMenuState: the TClass object, GetClass, the functions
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

class ACollectiblesMenuState {
    TDECLARE_CLASS();

public:
    ACollectiblesMenuState() __asm__("fn_7F04833C");

    TUINT8 m_aUnk[0x1f04];
};

TClass *ACollectiblesMenuState::GetClass() const { return &ms_oClass; }
TObject *ACollectiblesMenuState::CreateTObject() { return (TObject *)new ACollectiblesMenuState(); }
TObject *ACollectiblesMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACollectiblesMenuState(); }
void ACollectiblesMenuState::InitialiseClass() {}
void ACollectiblesMenuState::DeinitialiseClass() {}
TClass ACollectiblesMenuState::ms_oClass("ACollectiblesMenuState", &ABaseMenuState::ms_oClass, ACollectiblesMenuState::CreateTObject, ACollectiblesMenuState::CreateTObjectInPlace,
                       ACollectiblesMenuState::InitialiseClass, ACollectiblesMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACollectiblesMenuState), 4);
