// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANewGameRestartMenuState: the TClass object, GetClass, the functions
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

class ANewGameRestartMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ANewGameRestartMenuState();

    ANewGameRestartMenuState() __asm__("fn_7F057604");

    TUINT8 m_aUnk[0x15c8];
};

TClass *ANewGameRestartMenuState::GetClass() const { return &ms_oClass; }
TObject *ANewGameRestartMenuState::CreateTObject() { return (TObject *)new ANewGameRestartMenuState(); }
TObject *ANewGameRestartMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANewGameRestartMenuState(); }
void ANewGameRestartMenuState::InitialiseClass() {}
void ANewGameRestartMenuState::DeinitialiseClass() {}
TClass ANewGameRestartMenuState::ms_oClass("ANewGameRestartMenuState", &ABaseMenuState::ms_oClass, ANewGameRestartMenuState::CreateTObject, ANewGameRestartMenuState::CreateTObjectInPlace,
                       ANewGameRestartMenuState::InitialiseClass, ANewGameRestartMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANewGameRestartMenuState), 4);

ANewGameRestartMenuState::~ANewGameRestartMenuState() {}
