// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATrophyViewerState: the TClass object, GetClass, the functions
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

class ATrophyViewerState {
    TDECLARE_CLASS();

public:
    ATrophyViewerState() __asm__("fn_7F05275C");

    TUINT8 m_aUnk[0x108];
};

TClass *ATrophyViewerState::GetClass() const { return &ms_oClass; }
TObject *ATrophyViewerState::CreateTObject() { return (TObject *)new ATrophyViewerState(); }
TObject *ATrophyViewerState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATrophyViewerState(); }
void ATrophyViewerState::InitialiseClass() {}
void ATrophyViewerState::DeinitialiseClass() {}
TClass ATrophyViewerState::ms_oClass("ATrophyViewerState", &AGameState::ms_oClass, ATrophyViewerState::CreateTObject, ATrophyViewerState::CreateTObjectInPlace,
                       ATrophyViewerState::InitialiseClass, ATrophyViewerState::DeinitialiseClass, 0x10000,
                       sizeof(ATrophyViewerState), 4);
