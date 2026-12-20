// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABonusLevelObjectiveMenuState: the TClass object, GetClass, the functions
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

class ABonusLevelObjectiveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ABonusLevelObjectiveMenuState();

    ABonusLevelObjectiveMenuState() __asm__("fn_7F0599C8");

    TUINT8 m_aUnk[0x15d0];
};

TClass *ABonusLevelObjectiveMenuState::GetClass() const { return &ms_oClass; }
TObject *ABonusLevelObjectiveMenuState::CreateTObject() { return (TObject *)new ABonusLevelObjectiveMenuState(); }
TObject *ABonusLevelObjectiveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABonusLevelObjectiveMenuState(); }
void ABonusLevelObjectiveMenuState::InitialiseClass() {}
void ABonusLevelObjectiveMenuState::DeinitialiseClass() {}
TClass ABonusLevelObjectiveMenuState::ms_oClass("ABonusLevelObjectiveMenuState", &ABaseMenuState::ms_oClass, ABonusLevelObjectiveMenuState::CreateTObject, ABonusLevelObjectiveMenuState::CreateTObjectInPlace,
                       ABonusLevelObjectiveMenuState::InitialiseClass, ABonusLevelObjectiveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABonusLevelObjectiveMenuState), 4);

ABonusLevelObjectiveMenuState::~ABonusLevelObjectiveMenuState() {}
