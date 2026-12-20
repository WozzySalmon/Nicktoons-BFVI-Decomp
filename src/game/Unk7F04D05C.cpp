// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFailedAutosaveMenuState: the TClass object, GetClass, the functions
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

class AFailedAutosaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AFailedAutosaveMenuState();

    AFailedAutosaveMenuState() __asm__("fn_7F04D0CC");

    TUINT8 m_aUnk[0x15c8];
};

TClass *AFailedAutosaveMenuState::GetClass() const { return &ms_oClass; }
TObject *AFailedAutosaveMenuState::CreateTObject() { return (TObject *)new AFailedAutosaveMenuState(); }
TObject *AFailedAutosaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFailedAutosaveMenuState(); }
void AFailedAutosaveMenuState::InitialiseClass() {}
void AFailedAutosaveMenuState::DeinitialiseClass() {}
TClass AFailedAutosaveMenuState::ms_oClass("AFailedAutosaveMenuState", &ABaseMenuState::ms_oClass, AFailedAutosaveMenuState::CreateTObject, AFailedAutosaveMenuState::CreateTObjectInPlace,
                       AFailedAutosaveMenuState::InitialiseClass, AFailedAutosaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AFailedAutosaveMenuState), 4);

AFailedAutosaveMenuState::~AFailedAutosaveMenuState() {}
