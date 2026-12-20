// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropHUBCheckpoint: the TClass object, GetClass, the functions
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

class APropHUBCheckpoint {
    TDECLARE_CLASS();

public:
    APropHUBCheckpoint() __asm__("fn_7F120700");

    TUINT8 m_aUnk[0xac];
};

TClass *APropHUBCheckpoint::GetClass() const { return &ms_oClass; }
TObject *APropHUBCheckpoint::CreateTObject() { return (TObject *)new APropHUBCheckpoint(); }
TObject *APropHUBCheckpoint::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropHUBCheckpoint(); }
void APropHUBCheckpoint::InitialiseClass() {}
void APropHUBCheckpoint::DeinitialiseClass() {}
TClass APropHUBCheckpoint::ms_oClass("APropHUBCheckpoint", &AInvisibleEntity::ms_oClass, APropHUBCheckpoint::CreateTObject, APropHUBCheckpoint::CreateTObjectInPlace,
                       APropHUBCheckpoint::InitialiseClass, APropHUBCheckpoint::DeinitialiseClass, 0x10000,
                       sizeof(APropHUBCheckpoint), 16);
