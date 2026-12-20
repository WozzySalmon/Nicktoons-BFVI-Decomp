// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAutosaveWaitState: the TClass object, GetClass, the functions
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

class AAutosaveWaitState {
    TDECLARE_CLASS();

public:
    AAutosaveWaitState() __asm__("fn_7F03CB68");

    TUINT8 m_aUnk[0x294];
};

TClass *AAutosaveWaitState::GetClass() const { return &ms_oClass; }
TObject *AAutosaveWaitState::CreateTObject() { return (TObject *)new AAutosaveWaitState(); }
TObject *AAutosaveWaitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAutosaveWaitState(); }
void AAutosaveWaitState::InitialiseClass() {}
void AAutosaveWaitState::DeinitialiseClass() {}
TClass AAutosaveWaitState::ms_oClass("AAutosaveWaitState", &AGameState::ms_oClass, AAutosaveWaitState::CreateTObject, AAutosaveWaitState::CreateTObjectInPlace,
                       AAutosaveWaitState::InitialiseClass, AAutosaveWaitState::DeinitialiseClass, 0x0,
                       sizeof(AAutosaveWaitState), 4);
