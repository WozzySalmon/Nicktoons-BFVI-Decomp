// Stub written by tools/gen_class_stubs.py: only the registration of
// class AArtistMenuState: the TClass object, GetClass, the functions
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

class AArtistMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AArtistMenuState();

    AArtistMenuState() __asm__("fn_7F0551EC");

    TUINT8 m_aUnk[0x15c8];
};

TClass *AArtistMenuState::GetClass() const { return &ms_oClass; }
TObject *AArtistMenuState::CreateTObject() { return (TObject *)new AArtistMenuState(); }
TObject *AArtistMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AArtistMenuState(); }
void AArtistMenuState::InitialiseClass() {}
void AArtistMenuState::DeinitialiseClass() {}
TClass AArtistMenuState::ms_oClass("AArtistMenuState", &ABaseMenuState::ms_oClass, AArtistMenuState::CreateTObject, AArtistMenuState::CreateTObjectInPlace,
                       AArtistMenuState::InitialiseClass, AArtistMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AArtistMenuState), 4);

AArtistMenuState::~AArtistMenuState() {}
