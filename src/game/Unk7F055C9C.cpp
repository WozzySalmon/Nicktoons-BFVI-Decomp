// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABonus2MenuState: the TClass object, GetClass, the functions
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

class ABonus2MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ABonus2MenuState();

    ABonus2MenuState() __asm__("fn_7F055D0C");

    TUINT8 m_aUnk[0x15c8];
};

TClass *ABonus2MenuState::GetClass() const { return &ms_oClass; }
TObject *ABonus2MenuState::CreateTObject() { return (TObject *)new ABonus2MenuState(); }
TObject *ABonus2MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABonus2MenuState(); }
void ABonus2MenuState::InitialiseClass() {}
void ABonus2MenuState::DeinitialiseClass() {}
TClass ABonus2MenuState::ms_oClass("ABonus2MenuState", &ABaseMenuState::ms_oClass, ABonus2MenuState::CreateTObject, ABonus2MenuState::CreateTObjectInPlace,
                       ABonus2MenuState::InitialiseClass, ABonus2MenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABonus2MenuState), 4);

ABonus2MenuState::~ABonus2MenuState() {}
