// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABaseMenuState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AGameState {
public:
    static TClass ms_oClass;
};

class ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABaseMenuState() __asm__("fn_7F044A50");

    TUINT8 m_aUnk[0x15c8];
};

TClass *ABaseMenuState::GetClass() const { return &ms_oClass; }
TObject *ABaseMenuState::CreateTObject() { return (TObject *)new ABaseMenuState(); }
TObject *ABaseMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABaseMenuState(); }
void ABaseMenuState::InitialiseClass() {}
void ABaseMenuState::DeinitialiseClass() {}
TClass ABaseMenuState::ms_oClass("ABaseMenuState", &AGameState::ms_oClass, ABaseMenuState::CreateTObject, ABaseMenuState::CreateTObjectInPlace,
                       ABaseMenuState::InitialiseClass, ABaseMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABaseMenuState), 4);
