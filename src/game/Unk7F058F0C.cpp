// Stub written by tools/gen_class_stubs.py: only the registration of
// class APreLoadGameMenuState: the TClass object, GetClass, the functions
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

class APreLoadGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~APreLoadGameMenuState();

    APreLoadGameMenuState() __asm__("fn_7F058F7C");

    TUINT8 m_aUnk[0x15d0];
};

TClass *APreLoadGameMenuState::GetClass() const { return &ms_oClass; }
TObject *APreLoadGameMenuState::CreateTObject() { return (TObject *)new APreLoadGameMenuState(); }
TObject *APreLoadGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APreLoadGameMenuState(); }
void APreLoadGameMenuState::InitialiseClass() {}
void APreLoadGameMenuState::DeinitialiseClass() {}
TClass APreLoadGameMenuState::ms_oClass("APreLoadGameMenuState", &ABaseMenuState::ms_oClass, APreLoadGameMenuState::CreateTObject, APreLoadGameMenuState::CreateTObjectInPlace,
                       APreLoadGameMenuState::InitialiseClass, APreLoadGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(APreLoadGameMenuState), 4);

APreLoadGameMenuState::~APreLoadGameMenuState() {}
