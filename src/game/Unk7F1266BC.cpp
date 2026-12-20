// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropQuicksand: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AInvisibleEntity {
public:
    static TClass ms_oClass;
};

class APropQuicksand {
    TDECLARE_CLASS();

public:
    APropQuicksand() __asm__("fn_7F12672C");

    TUINT8 m_aUnk[0xbc];
};

TClass *APropQuicksand::GetClass() const { return &ms_oClass; }
TObject *APropQuicksand::CreateTObject() { return (TObject *)new APropQuicksand(); }
TObject *APropQuicksand::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropQuicksand(); }
void APropQuicksand::InitialiseClass() {}
void APropQuicksand::DeinitialiseClass() {}
TClass APropQuicksand::ms_oClass("APropQuicksand", &AInvisibleEntity::ms_oClass, APropQuicksand::CreateTObject, APropQuicksand::CreateTObjectInPlace,
                       APropQuicksand::InitialiseClass, APropQuicksand::DeinitialiseClass, 0x10000,
                       sizeof(APropQuicksand), 16);
