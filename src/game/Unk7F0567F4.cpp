// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACreateSaveGameMenuState: the TClass object, GetClass, the functions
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

class ACreateSaveGameMenuState {
    TDECLARE_CLASS();

public:
    ACreateSaveGameMenuState() __asm__("fn_7F056864");

    TUINT8 m_aUnk[0x15d4];
};

TClass *ACreateSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ACreateSaveGameMenuState::CreateTObject() { return (TObject *)new ACreateSaveGameMenuState(); }
TObject *ACreateSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACreateSaveGameMenuState(); }
void ACreateSaveGameMenuState::InitialiseClass() {}
void ACreateSaveGameMenuState::DeinitialiseClass() {}
TClass ACreateSaveGameMenuState::ms_oClass("ACreateSaveGameMenuState", &ABaseMenuState::ms_oClass, ACreateSaveGameMenuState::CreateTObject, ACreateSaveGameMenuState::CreateTObjectInPlace,
                       ACreateSaveGameMenuState::InitialiseClass, ACreateSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACreateSaveGameMenuState), 4);
