// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAct1MenuState: the TClass object, GetClass, the functions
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

class AAct1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AAct1MenuState();

    AAct1MenuState() __asm__("fn_7F054210");

    TUINT8 m_aUnk[0x15c8];
};

TClass *AAct1MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct1MenuState::CreateTObject() { return (TObject *)new AAct1MenuState(); }
TObject *AAct1MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct1MenuState(); }
void AAct1MenuState::InitialiseClass() {}
void AAct1MenuState::DeinitialiseClass() {}
TClass AAct1MenuState::ms_oClass("AAct1MenuState", &ABaseMenuState::ms_oClass, AAct1MenuState::CreateTObject, AAct1MenuState::CreateTObjectInPlace,
                       AAct1MenuState::InitialiseClass, AAct1MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct1MenuState), 4);

AAct1MenuState::~AAct1MenuState() {}
