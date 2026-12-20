// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSky: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AInvisibleEntity : public TObject {
public:
    virtual ~AInvisibleEntity();
    static TClass ms_oClass;
};

class APropSky : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropSky();

    APropSky() __asm__("fn_7F12FEC8");

    TUINT8 m_aUnk[0x9c];
};

TClass *APropSky::GetClass() const { return &ms_oClass; }
TObject *APropSky::CreateTObject() { return (TObject *)new APropSky(); }
TObject *APropSky::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropSky(); }
void APropSky::InitialiseClass() {}
void APropSky::DeinitialiseClass() {}
TClass APropSky::ms_oClass("APropSky", &AInvisibleEntity::ms_oClass, APropSky::CreateTObject, APropSky::CreateTObjectInPlace,
                       APropSky::InitialiseClass, APropSky::DeinitialiseClass, 0x10000,
                       sizeof(APropSky), 16);

APropSky::~APropSky() {}
