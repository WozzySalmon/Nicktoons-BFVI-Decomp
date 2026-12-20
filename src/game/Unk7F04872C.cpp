// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AControllerHelpMenuState and ControllerHelpTrySavingState: the TClass object, GetClass, the functions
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

class AControllerHelpMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AControllerHelpMenuState();

    AControllerHelpMenuState() __asm__("fn_7F04888C");

    TUINT8 m_aUnk[0x17dc];
};

class ControllerHelpTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    virtual ~ControllerHelpTrySavingState() {};

    TUINT8 m_aUnk[0x2d4];
};

TClass *AControllerHelpMenuState::GetClass() const { return &ms_oClass; }
TObject *AControllerHelpMenuState::CreateTObject() { return (TObject *)new AControllerHelpMenuState(); }
TObject *AControllerHelpMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AControllerHelpMenuState(); }
void AControllerHelpMenuState::InitialiseClass() {}
void AControllerHelpMenuState::DeinitialiseClass() {}
TClass AControllerHelpMenuState::ms_oClass("AControllerHelpMenuState", &ABaseMenuState::ms_oClass, AControllerHelpMenuState::CreateTObject, AControllerHelpMenuState::CreateTObjectInPlace,
                       AControllerHelpMenuState::InitialiseClass, AControllerHelpMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AControllerHelpMenuState), 4);

AControllerHelpMenuState::~AControllerHelpMenuState() {}

TDEFINE_CLASS_NORUNTIME(ControllerHelpTrySavingState, SaveLoadSKU, 0x10000, 1);
