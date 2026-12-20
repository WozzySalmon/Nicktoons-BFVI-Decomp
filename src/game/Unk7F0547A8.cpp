// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAct2MenuState: the TClass object, GetClass, the functions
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

class AAct2MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AAct2MenuState();

    AAct2MenuState() __asm__("fn_7F054818");

    TUINT8 m_aUnk[0x15c8];
};

TClass *AAct2MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct2MenuState::CreateTObject() { return (TObject *)new AAct2MenuState(); }
TObject *AAct2MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct2MenuState(); }
void AAct2MenuState::InitialiseClass() {}
void AAct2MenuState::DeinitialiseClass() {}
TClass AAct2MenuState::ms_oClass("AAct2MenuState", &ABaseMenuState::ms_oClass, AAct2MenuState::CreateTObject, AAct2MenuState::CreateTObjectInPlace,
                       AAct2MenuState::InitialiseClass, AAct2MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct2MenuState), 4);

AAct2MenuState::~AAct2MenuState() {}
