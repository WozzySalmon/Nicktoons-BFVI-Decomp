// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANewGameSaveMenuState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseMenuState : public TObject {
public:
    virtual ~ABaseMenuState();
    static TClass ms_oClass;
};

class ANewGameSaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ANewGameSaveMenuState();

    ANewGameSaveMenuState() __asm__("fn_7F057934");

    TUINT8 m_aUnk[0x15dc];
};

TClass *ANewGameSaveMenuState::GetClass() const { return &ms_oClass; }
TObject *ANewGameSaveMenuState::CreateTObject() { return (TObject *)new ANewGameSaveMenuState(); }
TObject *ANewGameSaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANewGameSaveMenuState(); }
void ANewGameSaveMenuState::InitialiseClass() {}
void ANewGameSaveMenuState::DeinitialiseClass() {}
TClass ANewGameSaveMenuState::ms_oClass("ANewGameSaveMenuState", &ABaseMenuState::ms_oClass, ANewGameSaveMenuState::CreateTObject, ANewGameSaveMenuState::CreateTObjectInPlace,
                       ANewGameSaveMenuState::InitialiseClass, ANewGameSaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANewGameSaveMenuState), 4);

ANewGameSaveMenuState::~ANewGameSaveMenuState() {}
