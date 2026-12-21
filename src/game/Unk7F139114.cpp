// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropRipZipper: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class APropCatapult {
public:
    static TClass ms_oClass;
};

class APropRipZipper {
    TDECLARE_CLASS();

public:
    APropRipZipper() __asm__("fn_7F139184");

    TUINT8 m_aUnk[0x37c];
};

TClass *APropRipZipper::GetClass() const { return &ms_oClass; }
TObject *APropRipZipper::CreateTObject() { return (TObject *)new APropRipZipper(); }
TObject *APropRipZipper::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropRipZipper(); }
void APropRipZipper::InitialiseClass() {}
void APropRipZipper::DeinitialiseClass() {}
TClass APropRipZipper::ms_oClass("APropRipZipper", &APropCatapult::ms_oClass, APropRipZipper::CreateTObject, APropRipZipper::CreateTObjectInPlace,
                       APropRipZipper::InitialiseClass, APropRipZipper::DeinitialiseClass, 0x10000,
                       sizeof(APropRipZipper), 16);
