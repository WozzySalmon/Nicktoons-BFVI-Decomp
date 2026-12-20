// Stub written by tools/gen_class_stubs.py: only the registration of
// class AEndOfGameState: the TClass object, GetClass, the functions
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

class AEndOfGameState {
    TDECLARE_CLASS();

public:
    AEndOfGameState() __asm__("fn_7F04C9BC");

    TUINT8 m_aUnk[0x15e8];
};

TClass *AEndOfGameState::GetClass() const { return &ms_oClass; }
TObject *AEndOfGameState::CreateTObject() { return (TObject *)new AEndOfGameState(); }
TObject *AEndOfGameState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEndOfGameState(); }
void AEndOfGameState::InitialiseClass() {}
void AEndOfGameState::DeinitialiseClass() {}
TClass AEndOfGameState::ms_oClass("AEndOfGameState", &ABaseMenuState::ms_oClass, AEndOfGameState::CreateTObject, AEndOfGameState::CreateTObjectInPlace,
                       AEndOfGameState::InitialiseClass, AEndOfGameState::DeinitialiseClass, 0x10000,
                       sizeof(AEndOfGameState), 4);
