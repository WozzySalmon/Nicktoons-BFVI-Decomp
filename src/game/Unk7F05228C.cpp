// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATestLevelSelectState: the TClass object, GetClass, the functions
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

class ATestLevelSelectState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ATestLevelSelectState();

    ATestLevelSelectState() __asm__("fn_7F0522FC");

    TUINT8 m_aUnk[0x15c8];
};

TClass *ATestLevelSelectState::GetClass() const { return &ms_oClass; }
TObject *ATestLevelSelectState::CreateTObject() { return (TObject *)new ATestLevelSelectState(); }
TObject *ATestLevelSelectState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATestLevelSelectState(); }
void ATestLevelSelectState::InitialiseClass() {}
void ATestLevelSelectState::DeinitialiseClass() {}
TClass ATestLevelSelectState::ms_oClass("ATestLevelSelectState", &ABaseMenuState::ms_oClass, ATestLevelSelectState::CreateTObject, ATestLevelSelectState::CreateTObjectInPlace,
                       ATestLevelSelectState::InitialiseClass, ATestLevelSelectState::DeinitialiseClass, 0x10000,
                       sizeof(ATestLevelSelectState), 4);

ATestLevelSelectState::~ATestLevelSelectState() {}
