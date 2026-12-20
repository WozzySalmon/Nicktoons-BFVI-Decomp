// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATestState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGameState : public TObject {
public:
    virtual ~AGameState();
    static TClass ms_oClass;
};

class ATestState : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~ATestState();

    ATestState() __asm__("fn_7F044728");

    TUINT8 m_aUnk[0x28];
};

TClass *ATestState::GetClass() const { return &ms_oClass; }
TObject *ATestState::CreateTObject() { return (TObject *)new ATestState(); }
TObject *ATestState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATestState(); }
void ATestState::InitialiseClass() {}
void ATestState::DeinitialiseClass() {}
TClass ATestState::ms_oClass("ATestState", &AGameState::ms_oClass, ATestState::CreateTObject, ATestState::CreateTObjectInPlace,
                       ATestState::InitialiseClass, ATestState::DeinitialiseClass, 0x10000,
                       sizeof(ATestState), 4);

ATestState::~ATestState() {}
