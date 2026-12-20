// Stub written by tools/gen_class_stubs.py: only the registration of
// class AInGameEnableAutosaveState: the TClass object, GetClass, the functions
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

class AInGameEnableAutosaveState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AInGameEnableAutosaveState();

    AInGameEnableAutosaveState() __asm__("fn_7F0656F8");

    TUINT8 m_aUnk[0x15c8];
};

TClass *AInGameEnableAutosaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameEnableAutosaveState::CreateTObject() { return (TObject *)new AInGameEnableAutosaveState(); }
TObject *AInGameEnableAutosaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameEnableAutosaveState(); }
void AInGameEnableAutosaveState::InitialiseClass() {}
void AInGameEnableAutosaveState::DeinitialiseClass() {}
TClass AInGameEnableAutosaveState::ms_oClass("AInGameEnableAutosaveState", &ABaseMenuState::ms_oClass, AInGameEnableAutosaveState::CreateTObject, AInGameEnableAutosaveState::CreateTObjectInPlace,
                       AInGameEnableAutosaveState::InitialiseClass, AInGameEnableAutosaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameEnableAutosaveState), 4);

AInGameEnableAutosaveState::~AInGameEnableAutosaveState() {}
