// Stub written by tools/gen_class_stubs.py: only the registration of
// class AHealthMenuState: the TClass object, GetClass, the functions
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

class AHealthMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~AHealthMenuState();

    AHealthMenuState() __asm__("fn_7F04DE3C");

    TUINT8 m_aUnk[0x30];
};

TClass *AHealthMenuState::GetClass() const { return &ms_oClass; }
TObject *AHealthMenuState::CreateTObject() { return (TObject *)new AHealthMenuState(); }
TObject *AHealthMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AHealthMenuState(); }
void AHealthMenuState::InitialiseClass() {}
void AHealthMenuState::DeinitialiseClass() {}
TClass AHealthMenuState::ms_oClass("AHealthMenuState", &AGameState::ms_oClass, AHealthMenuState::CreateTObject, AHealthMenuState::CreateTObjectInPlace,
                       AHealthMenuState::InitialiseClass, AHealthMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AHealthMenuState), 4);

AHealthMenuState::~AHealthMenuState() {}
