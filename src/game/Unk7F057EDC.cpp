// Stub written by tools/gen_class_stubs.py: only the registration of
// class APreNewGameMenuState: the TClass object, GetClass, the functions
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

class APreNewGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~APreNewGameMenuState();

    APreNewGameMenuState() __asm__("fn_7F057F4C");

    TUINT8 m_aUnk[0x15d0];
};

TClass *APreNewGameMenuState::GetClass() const { return &ms_oClass; }
TObject *APreNewGameMenuState::CreateTObject() { return (TObject *)new APreNewGameMenuState(); }
TObject *APreNewGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APreNewGameMenuState(); }
void APreNewGameMenuState::InitialiseClass() {}
void APreNewGameMenuState::DeinitialiseClass() {}
TClass APreNewGameMenuState::ms_oClass("APreNewGameMenuState", &ABaseMenuState::ms_oClass, APreNewGameMenuState::CreateTObject, APreNewGameMenuState::CreateTObjectInPlace,
                       APreNewGameMenuState::InitialiseClass, APreNewGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(APreNewGameMenuState), 4);

APreNewGameMenuState::~APreNewGameMenuState() {}
