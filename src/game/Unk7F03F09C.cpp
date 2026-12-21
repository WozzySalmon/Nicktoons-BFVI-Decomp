// Stub written by tools/gen_class_stubs.py: only the registration of
// class AInGameState: the TClass object, GetClass, the functions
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

class AInGameState {
    TDECLARE_CLASS();

public:
    AInGameState() __asm__("fn_7F03F10C");

    TUINT8 m_aUnk[0xac];
};

TClass *AInGameState::GetClass() const { return &ms_oClass; }
TObject *AInGameState::CreateTObject() { return (TObject *)new AInGameState(); }
TObject *AInGameState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameState(); }
void AInGameState::InitialiseClass() {}
void AInGameState::DeinitialiseClass() {}
TClass AInGameState::ms_oClass("AInGameState", &AGameState::ms_oClass, AInGameState::CreateTObject, AInGameState::CreateTObjectInPlace,
                       AInGameState::InitialiseClass, AInGameState::DeinitialiseClass, 0x0,
                       sizeof(AInGameState), 16);
