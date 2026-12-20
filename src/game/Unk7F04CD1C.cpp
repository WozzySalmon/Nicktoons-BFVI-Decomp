// Stub written by tools/gen_class_stubs.py: only the registration of
// class AExtrasMenuState: the TClass object, GetClass, the functions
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

class AExtrasMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AExtrasMenuState();

    AExtrasMenuState() __asm__("fn_7F04CD8C");

    TUINT8 m_aUnk[0x15c8];
};

TClass *AExtrasMenuState::GetClass() const { return &ms_oClass; }
TObject *AExtrasMenuState::CreateTObject() { return (TObject *)new AExtrasMenuState(); }
TObject *AExtrasMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AExtrasMenuState(); }
void AExtrasMenuState::InitialiseClass() {}
void AExtrasMenuState::DeinitialiseClass() {}
TClass AExtrasMenuState::ms_oClass("AExtrasMenuState", &ABaseMenuState::ms_oClass, AExtrasMenuState::CreateTObject, AExtrasMenuState::CreateTObjectInPlace,
                       AExtrasMenuState::InitialiseClass, AExtrasMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AExtrasMenuState), 4);

AExtrasMenuState::~AExtrasMenuState() {}
