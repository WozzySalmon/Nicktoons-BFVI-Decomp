// Stub written by tools/gen_class_stubs.py: only the registration of
// class AInGameDisableAutosaveState: the TClass object, GetClass, the functions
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

class AInGameDisableAutosaveState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AInGameDisableAutosaveState();

    AInGameDisableAutosaveState() __asm__("fn_7F065428");

    TUINT8 m_aUnk[0x15cc];
};

TClass *AInGameDisableAutosaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameDisableAutosaveState::CreateTObject() { return (TObject *)new AInGameDisableAutosaveState(); }
TObject *AInGameDisableAutosaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameDisableAutosaveState(); }
void AInGameDisableAutosaveState::InitialiseClass() {}
void AInGameDisableAutosaveState::DeinitialiseClass() {}
TClass AInGameDisableAutosaveState::ms_oClass("AInGameDisableAutosaveState", &ABaseMenuState::ms_oClass, AInGameDisableAutosaveState::CreateTObject, AInGameDisableAutosaveState::CreateTObjectInPlace,
                       AInGameDisableAutosaveState::InitialiseClass, AInGameDisableAutosaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameDisableAutosaveState), 4);

AInGameDisableAutosaveState::~AInGameDisableAutosaveState() {}
