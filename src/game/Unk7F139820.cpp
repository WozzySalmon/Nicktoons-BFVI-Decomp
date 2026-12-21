// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropPlayerTeleport: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class APropTrigger {
public:
    static TClass ms_oClass;
};

class APropPlayerTeleport {
    TDECLARE_CLASS();

public:
    APropPlayerTeleport() __asm__("fn_7F139890");

    TUINT8 m_aUnk[0x14c];
};

TClass *APropPlayerTeleport::GetClass() const { return &ms_oClass; }
TObject *APropPlayerTeleport::CreateTObject() { return (TObject *)new APropPlayerTeleport(); }
TObject *APropPlayerTeleport::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropPlayerTeleport(); }
void APropPlayerTeleport::InitialiseClass() {}
void APropPlayerTeleport::DeinitialiseClass() {}
TClass APropPlayerTeleport::ms_oClass("APropPlayerTeleport", &APropTrigger::ms_oClass, APropPlayerTeleport::CreateTObject, APropPlayerTeleport::CreateTObjectInPlace,
                       APropPlayerTeleport::InitialiseClass, APropPlayerTeleport::DeinitialiseClass, 0x10000,
                       sizeof(APropPlayerTeleport), 16);
