// Stub written by tools/gen_class_stubs.py: only the registration of
// class AReturnToBaseCampState: the TClass object, GetClass, the functions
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

class AReturnToBaseCampState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AReturnToBaseCampState();

    AReturnToBaseCampState() __asm__("fn_7F051500");

    TUINT8 m_aUnk[0x15c8];
};

TClass *AReturnToBaseCampState::GetClass() const { return &ms_oClass; }
TObject *AReturnToBaseCampState::CreateTObject() { return (TObject *)new AReturnToBaseCampState(); }
TObject *AReturnToBaseCampState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AReturnToBaseCampState(); }
void AReturnToBaseCampState::InitialiseClass() {}
void AReturnToBaseCampState::DeinitialiseClass() {}
TClass AReturnToBaseCampState::ms_oClass("AReturnToBaseCampState", &ABaseMenuState::ms_oClass, AReturnToBaseCampState::CreateTObject, AReturnToBaseCampState::CreateTObjectInPlace,
                       AReturnToBaseCampState::InitialiseClass, AReturnToBaseCampState::DeinitialiseClass, 0x10000,
                       sizeof(AReturnToBaseCampState), 4);

AReturnToBaseCampState::~AReturnToBaseCampState() {}
