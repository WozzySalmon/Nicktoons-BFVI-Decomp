// Stub written by tools/gen_class_stubs.py: only the registration of
// class AOptionsMenuState: the TClass object, GetClass, the functions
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

class AOptionsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AOptionsMenuState();

    AOptionsMenuState() __asm__("fn_7F0511C0");

    TUINT8 m_aUnk[0x15c8];
};

TClass *AOptionsMenuState::GetClass() const { return &ms_oClass; }
TObject *AOptionsMenuState::CreateTObject() { return (TObject *)new AOptionsMenuState(); }
TObject *AOptionsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AOptionsMenuState(); }
void AOptionsMenuState::InitialiseClass() {}
void AOptionsMenuState::DeinitialiseClass() {}
TClass AOptionsMenuState::ms_oClass("AOptionsMenuState", &ABaseMenuState::ms_oClass, AOptionsMenuState::CreateTObject, AOptionsMenuState::CreateTObjectInPlace,
                       AOptionsMenuState::InitialiseClass, AOptionsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AOptionsMenuState), 4);

AOptionsMenuState::~AOptionsMenuState() {}
