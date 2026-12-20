// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANewGameMenuState: the TClass object, GetClass, the functions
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

class ANewGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ANewGameMenuState();

    ANewGameMenuState() __asm__("fn_7F0571F8");

    TUINT8 m_aUnk[0x1bcc];
};

TClass *ANewGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ANewGameMenuState::CreateTObject() { return (TObject *)new ANewGameMenuState(); }
TObject *ANewGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANewGameMenuState(); }
void ANewGameMenuState::InitialiseClass() {}
void ANewGameMenuState::DeinitialiseClass() {}
TClass ANewGameMenuState::ms_oClass("ANewGameMenuState", &ABaseMenuState::ms_oClass, ANewGameMenuState::CreateTObject, ANewGameMenuState::CreateTObjectInPlace,
                       ANewGameMenuState::InitialiseClass, ANewGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANewGameMenuState), 4);

ANewGameMenuState::~ANewGameMenuState() {}
