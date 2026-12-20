// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASplashScreenState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseMenuState {
public:
    static TClass ms_oClass;
};

class ASplashScreenState {
    TDECLARE_CLASS();

public:
    ASplashScreenState() __asm__("fn_7F051DCC");

    TUINT8 m_aUnk[0x1934];
};

TClass *ASplashScreenState::GetClass() const { return &ms_oClass; }
TObject *ASplashScreenState::CreateTObject() { return (TObject *)new ASplashScreenState(); }
TObject *ASplashScreenState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASplashScreenState(); }
void ASplashScreenState::InitialiseClass() {}
void ASplashScreenState::DeinitialiseClass() {}
TClass ASplashScreenState::ms_oClass("ASplashScreenState", &ABaseMenuState::ms_oClass, ASplashScreenState::CreateTObject, ASplashScreenState::CreateTObjectInPlace,
                       ASplashScreenState::InitialiseClass, ASplashScreenState::DeinitialiseClass, 0x10000,
                       sizeof(ASplashScreenState), 4);
