// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATerrainLoadingStallState: the TClass object, GetClass, the functions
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

class ATerrainLoadingStallState {
    TDECLARE_CLASS();

public:
    ATerrainLoadingStallState() __asm__("fn_7F043FBC");

    TUINT8 m_aUnk[0x3a8];
};

TClass *ATerrainLoadingStallState::GetClass() const { return &ms_oClass; }
TObject *ATerrainLoadingStallState::CreateTObject() { return (TObject *)new ATerrainLoadingStallState(); }
TObject *ATerrainLoadingStallState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATerrainLoadingStallState(); }
void ATerrainLoadingStallState::InitialiseClass() {}
void ATerrainLoadingStallState::DeinitialiseClass() {}
TClass ATerrainLoadingStallState::ms_oClass("ATerrainLoadingStallState", &AGameState::ms_oClass, ATerrainLoadingStallState::CreateTObject, ATerrainLoadingStallState::CreateTObjectInPlace,
                       ATerrainLoadingStallState::InitialiseClass, ATerrainLoadingStallState::DeinitialiseClass, 0x10000,
                       sizeof(ATerrainLoadingStallState), 4);
