// Stub written by tools/gen_class_stubs.py: only the registration of
// class AChoosePlayersState: the TClass object, GetClass, the functions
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

class AChoosePlayersState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AChoosePlayersState();

    AChoosePlayersState() __asm__("fn_7F047ED0");

    TUINT8 m_aUnk[0x15d4];
};

TClass *AChoosePlayersState::GetClass() const { return &ms_oClass; }
TObject *AChoosePlayersState::CreateTObject() { return (TObject *)new AChoosePlayersState(); }
TObject *AChoosePlayersState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AChoosePlayersState(); }
void AChoosePlayersState::InitialiseClass() {}
void AChoosePlayersState::DeinitialiseClass() {}
TClass AChoosePlayersState::ms_oClass("AChoosePlayersState", &ABaseMenuState::ms_oClass, AChoosePlayersState::CreateTObject, AChoosePlayersState::CreateTObjectInPlace,
                       AChoosePlayersState::InitialiseClass, AChoosePlayersState::DeinitialiseClass, 0x10000,
                       sizeof(AChoosePlayersState), 4);

AChoosePlayersState::~AChoosePlayersState() {}
