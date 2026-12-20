// Stub written by tools/gen_class_stubs.py: only the registration of
// class ALoadGameMenuState: the TClass object, GetClass, the functions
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

class ALoadGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ALoadGameMenuState();

    ALoadGameMenuState() __asm__("fn_7F0587EC");

    TUINT8 m_aUnk[0x1bcc];
};

TClass *ALoadGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ALoadGameMenuState::CreateTObject() { return (TObject *)new ALoadGameMenuState(); }
TObject *ALoadGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ALoadGameMenuState(); }
void ALoadGameMenuState::InitialiseClass() {}
void ALoadGameMenuState::DeinitialiseClass() {}
TClass ALoadGameMenuState::ms_oClass("ALoadGameMenuState", &ABaseMenuState::ms_oClass, ALoadGameMenuState::CreateTObject, ALoadGameMenuState::CreateTObjectInPlace,
                       ALoadGameMenuState::InitialiseClass, ALoadGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ALoadGameMenuState), 4);

ALoadGameMenuState::~ALoadGameMenuState() {}
