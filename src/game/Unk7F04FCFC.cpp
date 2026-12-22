// Stub written by tools/gen_class_stubs.py: only the registration of
// class AMainMenuState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"

class AMainMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AMainMenuState();

    AMainMenuState() __asm__("fn_7F04FD6C");

};

TClass *AMainMenuState::GetClass() const { return &ms_oClass; }
TObject *AMainMenuState::CreateTObject() { return (TObject *)new AMainMenuState(); }
TObject *AMainMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AMainMenuState(); }
void AMainMenuState::InitialiseClass() {}
void AMainMenuState::DeinitialiseClass() {}
TClass AMainMenuState::ms_oClass("AMainMenuState", &ABaseMenuState::ms_oClass, AMainMenuState::CreateTObject, AMainMenuState::CreateTObjectInPlace,
                       AMainMenuState::InitialiseClass, AMainMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AMainMenuState), 4);

AMainMenuState::~AMainMenuState() {}
