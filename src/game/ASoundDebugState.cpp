// Unit 0x7F013A94-0x7F014BB4: ASoundDebugState.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2SList.h"
#include "game/AGameState.h"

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
