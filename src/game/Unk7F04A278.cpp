// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACutSceneBrowserState: the TClass object, GetClass, the functions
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

class ACutSceneBrowserState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ACutSceneBrowserState();

    ACutSceneBrowserState() __asm__("fn_7F04A2E8");

    TUINT8 m_aUnk[0x15d0];
};

TClass *ACutSceneBrowserState::GetClass() const { return &ms_oClass; }
TObject *ACutSceneBrowserState::CreateTObject() { return (TObject *)new ACutSceneBrowserState(); }
TObject *ACutSceneBrowserState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACutSceneBrowserState(); }
void ACutSceneBrowserState::InitialiseClass() {}
void ACutSceneBrowserState::DeinitialiseClass() {}
TClass ACutSceneBrowserState::ms_oClass("ACutSceneBrowserState", &ABaseMenuState::ms_oClass, ACutSceneBrowserState::CreateTObject, ACutSceneBrowserState::CreateTObjectInPlace,
                       ACutSceneBrowserState::InitialiseClass, ACutSceneBrowserState::DeinitialiseClass, 0x10000,
                       sizeof(ACutSceneBrowserState), 4);

ACutSceneBrowserState::~ACutSceneBrowserState() {}
