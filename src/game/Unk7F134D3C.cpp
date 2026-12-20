// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropHUBBuilding: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProp {
public:
    static TClass ms_oClass;
};

class APropHUBBuilding {
    TDECLARE_CLASS();

public:
    APropHUBBuilding() __asm__("fn_7F134DAC");

    TUINT8 m_aUnk[0x16c];
};

TClass *APropHUBBuilding::GetClass() const { return &ms_oClass; }
TObject *APropHUBBuilding::CreateTObject() { return (TObject *)new APropHUBBuilding(); }
TObject *APropHUBBuilding::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropHUBBuilding(); }
void APropHUBBuilding::InitialiseClass() {}
void APropHUBBuilding::DeinitialiseClass() {}
TClass APropHUBBuilding::ms_oClass("APropHUBBuilding", &AProp::ms_oClass, APropHUBBuilding::CreateTObject, APropHUBBuilding::CreateTObjectInPlace,
                       APropHUBBuilding::InitialiseClass, APropHUBBuilding::DeinitialiseClass, 0x10000,
                       sizeof(APropHUBBuilding), 16);
