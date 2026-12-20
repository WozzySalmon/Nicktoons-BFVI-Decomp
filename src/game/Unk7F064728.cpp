// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ACheatsMenuState and CheatTrySavingState: the TClass object, GetClass, the functions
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

class SaveLoadSKU : public TObject {
public:
    virtual ~SaveLoadSKU();
    static TClass ms_oClass;
};

class ACheatsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ACheatsMenuState();

    ACheatsMenuState() __asm__("fn_7F064888");

    TUINT8 m_aUnk[0x15e0];
};

class CheatTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    virtual ~CheatTrySavingState() {};

    TUINT8 m_aUnk[0x2d4];
};

TClass *ACheatsMenuState::GetClass() const { return &ms_oClass; }
TObject *ACheatsMenuState::CreateTObject() { return (TObject *)new ACheatsMenuState(); }
TObject *ACheatsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACheatsMenuState(); }
void ACheatsMenuState::InitialiseClass() {}
void ACheatsMenuState::DeinitialiseClass() {}
TClass ACheatsMenuState::ms_oClass("ACheatsMenuState", &ABaseMenuState::ms_oClass, ACheatsMenuState::CreateTObject, ACheatsMenuState::CreateTObjectInPlace,
                       ACheatsMenuState::InitialiseClass, ACheatsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACheatsMenuState), 4);

ACheatsMenuState::~ACheatsMenuState() {}

TDEFINE_CLASS_NORUNTIME(CheatTrySavingState, SaveLoadSKU, 0x10000, 1);
