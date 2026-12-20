// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTeleport: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropTrigger {
public:
    static TClass ms_oClass;
};

class APropTeleport {
    TDECLARE_CLASS();

public:
    APropTeleport() __asm__("fn_7F1280F0");

    TUINT8 m_aUnk[0x17c];
};

TClass *APropTeleport::GetClass() const { return &ms_oClass; }
TObject *APropTeleport::CreateTObject() { return (TObject *)new APropTeleport(); }
TObject *APropTeleport::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTeleport(); }
void APropTeleport::InitialiseClass() {}
void APropTeleport::DeinitialiseClass() {}
TClass APropTeleport::ms_oClass("APropTeleport", &APropTrigger::ms_oClass, APropTeleport::CreateTObject, APropTeleport::CreateTObjectInPlace,
                       APropTeleport::InitialiseClass, APropTeleport::DeinitialiseClass, 0x0,
                       sizeof(APropTeleport), 16);
