// Stub written by tools/gen_class_stubs.py: only the registration of
// class AEndLevelWaitState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGameState {
public:
    static TClass ms_oClass;
};

class AEndLevelWaitState {
    TDECLARE_CLASS();

public:
    AEndLevelWaitState() __asm__("fn_7F03DC5C");

    TUINT8 m_aUnk[0x3fc];
};

TClass *AEndLevelWaitState::GetClass() const { return &ms_oClass; }
TObject *AEndLevelWaitState::CreateTObject() { return (TObject *)new AEndLevelWaitState(); }
TObject *AEndLevelWaitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEndLevelWaitState(); }
void AEndLevelWaitState::InitialiseClass() {}
void AEndLevelWaitState::DeinitialiseClass() {}
TClass AEndLevelWaitState::ms_oClass("AEndLevelWaitState", &AGameState::ms_oClass, AEndLevelWaitState::CreateTObject, AEndLevelWaitState::CreateTObjectInPlace,
                       AEndLevelWaitState::InitialiseClass, AEndLevelWaitState::DeinitialiseClass, 0x10000,
                       sizeof(AEndLevelWaitState), 4);
