// Stub written by tools/gen_class_stubs.py: only the registration of
// class AChangedMemCardConfirmSaveMenuState: the TClass object, GetClass, the functions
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

class AChangedMemCardConfirmSaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AChangedMemCardConfirmSaveMenuState();

    AChangedMemCardConfirmSaveMenuState() __asm__("fn_7F0659B4");

    TUINT8 m_aUnk[0x15c8];
};

TClass *AChangedMemCardConfirmSaveMenuState::GetClass() const { return &ms_oClass; }
TObject *AChangedMemCardConfirmSaveMenuState::CreateTObject() { return (TObject *)new AChangedMemCardConfirmSaveMenuState(); }
TObject *AChangedMemCardConfirmSaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AChangedMemCardConfirmSaveMenuState(); }
void AChangedMemCardConfirmSaveMenuState::InitialiseClass() {}
void AChangedMemCardConfirmSaveMenuState::DeinitialiseClass() {}
TClass AChangedMemCardConfirmSaveMenuState::ms_oClass("AChangedMemCardConfirmSaveMenuState", &ABaseMenuState::ms_oClass, AChangedMemCardConfirmSaveMenuState::CreateTObject, AChangedMemCardConfirmSaveMenuState::CreateTObjectInPlace,
                       AChangedMemCardConfirmSaveMenuState::InitialiseClass, AChangedMemCardConfirmSaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AChangedMemCardConfirmSaveMenuState), 4);

AChangedMemCardConfirmSaveMenuState::~AChangedMemCardConfirmSaveMenuState() {}
