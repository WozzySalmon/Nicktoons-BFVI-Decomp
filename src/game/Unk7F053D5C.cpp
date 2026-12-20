// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVideoMenuState: the TClass object, GetClass, the functions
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

class AVideoMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AVideoMenuState();

    AVideoMenuState() __asm__("fn_7F053DCC");

    TUINT8 m_aUnk[0x1608];
};

TClass *AVideoMenuState::GetClass() const { return &ms_oClass; }
TObject *AVideoMenuState::CreateTObject() { return (TObject *)new AVideoMenuState(); }
TObject *AVideoMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVideoMenuState(); }
void AVideoMenuState::InitialiseClass() {}
void AVideoMenuState::DeinitialiseClass() {}
TClass AVideoMenuState::ms_oClass("AVideoMenuState", &ABaseMenuState::ms_oClass, AVideoMenuState::CreateTObject, AVideoMenuState::CreateTObjectInPlace,
                       AVideoMenuState::InitialiseClass, AVideoMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AVideoMenuState), 4);

AVideoMenuState::~AVideoMenuState() {}
