// Stub written by tools/gen_class_stubs.py: only the registration of
// class AConfirmCreateSaveGameMenuState: the TClass object, GetClass, the functions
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

class AConfirmCreateSaveGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AConfirmCreateSaveGameMenuState();

    AConfirmCreateSaveGameMenuState() __asm__("fn_7F05604C");

    TUINT8 m_aUnk[0x15cc];
};

TClass *AConfirmCreateSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *AConfirmCreateSaveGameMenuState::CreateTObject() { return (TObject *)new AConfirmCreateSaveGameMenuState(); }
TObject *AConfirmCreateSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmCreateSaveGameMenuState(); }
void AConfirmCreateSaveGameMenuState::InitialiseClass() {}
void AConfirmCreateSaveGameMenuState::DeinitialiseClass() {}
TClass AConfirmCreateSaveGameMenuState::ms_oClass("AConfirmCreateSaveGameMenuState", &ABaseMenuState::ms_oClass, AConfirmCreateSaveGameMenuState::CreateTObject, AConfirmCreateSaveGameMenuState::CreateTObjectInPlace,
                       AConfirmCreateSaveGameMenuState::InitialiseClass, AConfirmCreateSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmCreateSaveGameMenuState), 4);

AConfirmCreateSaveGameMenuState::~AConfirmCreateSaveGameMenuState() {}
