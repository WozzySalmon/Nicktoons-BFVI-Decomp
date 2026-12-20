// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASaveGameMenuState: the TClass object, GetClass, the functions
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

class ASaveGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ASaveGameMenuState();

    ASaveGameMenuState() __asm__("fn_7F0518CC");

    TUINT8 m_aUnk[0x15c8];
};

TClass *ASaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ASaveGameMenuState::CreateTObject() { return (TObject *)new ASaveGameMenuState(); }
TObject *ASaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASaveGameMenuState(); }
void ASaveGameMenuState::InitialiseClass() {}
void ASaveGameMenuState::DeinitialiseClass() {}
TClass ASaveGameMenuState::ms_oClass("ASaveGameMenuState", &ABaseMenuState::ms_oClass, ASaveGameMenuState::CreateTObject, ASaveGameMenuState::CreateTObjectInPlace,
                       ASaveGameMenuState::InitialiseClass, ASaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ASaveGameMenuState), 4);

ASaveGameMenuState::~ASaveGameMenuState() {}
