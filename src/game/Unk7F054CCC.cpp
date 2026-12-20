// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAct3MenuState: the TClass object, GetClass, the functions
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

class AAct3MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AAct3MenuState();

    AAct3MenuState() __asm__("fn_7F054D3C");

    TUINT8 m_aUnk[0x15c8];
};

TClass *AAct3MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct3MenuState::CreateTObject() { return (TObject *)new AAct3MenuState(); }
TObject *AAct3MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct3MenuState(); }
void AAct3MenuState::InitialiseClass() {}
void AAct3MenuState::DeinitialiseClass() {}
TClass AAct3MenuState::ms_oClass("AAct3MenuState", &ABaseMenuState::ms_oClass, AAct3MenuState::CreateTObject, AAct3MenuState::CreateTObjectInPlace,
                       AAct3MenuState::InitialiseClass, AAct3MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct3MenuState), 4);

AAct3MenuState::~AAct3MenuState() {}
