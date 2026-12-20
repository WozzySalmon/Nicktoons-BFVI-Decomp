// Stub written by tools/gen_class_stubs.py: only the registration of
// class AConfirmSaveGameMenuState: the TClass object, GetClass, the functions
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

class AConfirmSaveGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AConfirmSaveGameMenuState();

    AConfirmSaveGameMenuState() __asm__("fn_7F0564E4");

    TUINT8 m_aUnk[0x15d4];
};

TClass *AConfirmSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *AConfirmSaveGameMenuState::CreateTObject() { return (TObject *)new AConfirmSaveGameMenuState(); }
TObject *AConfirmSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmSaveGameMenuState(); }
void AConfirmSaveGameMenuState::InitialiseClass() {}
void AConfirmSaveGameMenuState::DeinitialiseClass() {}
TClass AConfirmSaveGameMenuState::ms_oClass("AConfirmSaveGameMenuState", &ABaseMenuState::ms_oClass, AConfirmSaveGameMenuState::CreateTObject, AConfirmSaveGameMenuState::CreateTObjectInPlace,
                       AConfirmSaveGameMenuState::InitialiseClass, AConfirmSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmSaveGameMenuState), 4);

AConfirmSaveGameMenuState::~AConfirmSaveGameMenuState() {}
