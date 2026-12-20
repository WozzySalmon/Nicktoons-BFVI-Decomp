// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASoundDebugState: the TClass object, GetClass, the functions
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

class ASoundDebugState {
    TDECLARE_CLASS();

public:
    ASoundDebugState() __asm__("fn_7F014870");

    TUINT8 m_aUnk[0x4c38];
};

TClass *ASoundDebugState::GetClass() const { return &ms_oClass; }
TObject *ASoundDebugState::CreateTObject() { return (TObject *)new ASoundDebugState(); }
TObject *ASoundDebugState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASoundDebugState(); }
void ASoundDebugState::InitialiseClass() {}
void ASoundDebugState::DeinitialiseClass() {}
TClass ASoundDebugState::ms_oClass("ASoundDebugState", &AGameState::ms_oClass, ASoundDebugState::CreateTObject, ASoundDebugState::CreateTObjectInPlace,
                       ASoundDebugState::InitialiseClass, ASoundDebugState::DeinitialiseClass, 0x10000,
                       sizeof(ASoundDebugState), 4);
