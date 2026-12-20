// Stub written by tools/gen_class_stubs.py: only the registration of
// class AConfirmLoadLevelState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseMenuState {
public:
    static TClass ms_oClass;
};

class AConfirmLoadLevelState {
    TDECLARE_CLASS();

public:
    AConfirmLoadLevelState() __asm__("fn_7F03D474");

    TUINT8 m_aUnk[0x15d4];
};

TClass *AConfirmLoadLevelState::GetClass() const { return &ms_oClass; }
TObject *AConfirmLoadLevelState::CreateTObject() { return (TObject *)new AConfirmLoadLevelState(); }
TObject *AConfirmLoadLevelState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmLoadLevelState(); }
void AConfirmLoadLevelState::InitialiseClass() {}
void AConfirmLoadLevelState::DeinitialiseClass() {}
TClass AConfirmLoadLevelState::ms_oClass("AConfirmLoadLevelState", &ABaseMenuState::ms_oClass, AConfirmLoadLevelState::CreateTObject, AConfirmLoadLevelState::CreateTObjectInPlace,
                       AConfirmLoadLevelState::InitialiseClass, AConfirmLoadLevelState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmLoadLevelState), 4);
