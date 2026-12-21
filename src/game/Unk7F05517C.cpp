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
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();
    static TClass ms_oClass;
};

class AArtistMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AArtistMenuState();

    virtual void fn_7F045094() __asm__("fn_7F045094");
    virtual void fn_7F04516C() __asm__("fn_7F04516C");
    virtual void fn_7F044B78() __asm__("fn_7F044B78");
    virtual void fn_7F055258() __asm__("fn_7F055258");
    virtual void fn_7F055370() __asm__("fn_7F055370");
    virtual void fn_7F045748() __asm__("fn_7F045748");
    virtual void fn_7F04568C() __asm__("fn_7F04568C");
    virtual void fn_7F044D04() __asm__("fn_7F044D04");
    virtual void fn_7F044D98() __asm__("fn_7F044D98");
    virtual void fn_7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual void fn_7F045064() __asm__("fn_7F045064");
    virtual void fn_7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual void fn_7F045174() __asm__("fn_7F045174");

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

AArtistMenuState::AArtistMenuState() {}

AArtistMenuState::~AArtistMenuState() {}
