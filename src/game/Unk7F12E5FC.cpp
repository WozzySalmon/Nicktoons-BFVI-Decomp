// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCrustyShell: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AProp {
public:
    static TClass ms_oClass;
};

class APropCrustyShell {
    TDECLARE_CLASS();

public:
    APropCrustyShell() __asm__("fn_7F12E66C");

    TUINT8 m_aUnk[0x24c];
};

TClass *APropCrustyShell::GetClass() const { return &ms_oClass; }
TObject *APropCrustyShell::CreateTObject() { return (TObject *)new APropCrustyShell(); }
TObject *APropCrustyShell::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCrustyShell(); }
void APropCrustyShell::InitialiseClass() {}
void APropCrustyShell::DeinitialiseClass() {}
TClass APropCrustyShell::ms_oClass("APropCrustyShell", &AProp::ms_oClass, APropCrustyShell::CreateTObject, APropCrustyShell::CreateTObjectInPlace,
                       APropCrustyShell::InitialiseClass, APropCrustyShell::DeinitialiseClass, 0x10000,
                       sizeof(APropCrustyShell), 16);
