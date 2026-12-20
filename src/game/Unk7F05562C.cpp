// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABonus1MenuState: the TClass object, GetClass, the functions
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

class ABonus1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ABonus1MenuState();

    ABonus1MenuState() __asm__("fn_7F05569C");

    TUINT8 m_aUnk[0x15c8];
};

TClass *ABonus1MenuState::GetClass() const { return &ms_oClass; }
TObject *ABonus1MenuState::CreateTObject() { return (TObject *)new ABonus1MenuState(); }
TObject *ABonus1MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABonus1MenuState(); }
void ABonus1MenuState::InitialiseClass() {}
void ABonus1MenuState::DeinitialiseClass() {}
TClass ABonus1MenuState::ms_oClass("ABonus1MenuState", &ABaseMenuState::ms_oClass, ABonus1MenuState::CreateTObject, ABonus1MenuState::CreateTObjectInPlace,
                       ABonus1MenuState::InitialiseClass, ABonus1MenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABonus1MenuState), 4);

ABonus1MenuState::~ABonus1MenuState() {}
