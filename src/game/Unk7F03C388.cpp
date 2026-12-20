// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAppInitState: the TClass object, GetClass, the functions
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

class AAppInitState : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~AAppInitState();

    AAppInitState() __asm__("fn_7F03C3F8");

    TUINT8 m_aUnk[0x28];
};

TClass *AAppInitState::GetClass() const { return &ms_oClass; }
TObject *AAppInitState::CreateTObject() { return (TObject *)new AAppInitState(); }
TObject *AAppInitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAppInitState(); }
void AAppInitState::InitialiseClass() {}
void AAppInitState::DeinitialiseClass() {}
TClass AAppInitState::ms_oClass("AAppInitState", &AGameState::ms_oClass, AAppInitState::CreateTObject, AAppInitState::CreateTObjectInPlace,
                       AAppInitState::InitialiseClass, AAppInitState::DeinitialiseClass, 0x10000,
                       sizeof(AAppInitState), 4);

AAppInitState::~AAppInitState() {}
