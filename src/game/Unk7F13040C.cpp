// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropWaterSoak: the TClass object, GetClass, the functions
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

class APropWaterSoak : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropWaterSoak();

    APropWaterSoak() __asm__("fn_7F13047C");

    TUINT8 m_aUnk[0x9c];
};

TClass *APropWaterSoak::GetClass() const { return &ms_oClass; }
TObject *APropWaterSoak::CreateTObject() { return (TObject *)new APropWaterSoak(); }
TObject *APropWaterSoak::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropWaterSoak(); }
void APropWaterSoak::InitialiseClass() {}
void APropWaterSoak::DeinitialiseClass() {}
TClass APropWaterSoak::ms_oClass("APropWaterSoak", &AInvisibleEntity::ms_oClass, APropWaterSoak::CreateTObject, APropWaterSoak::CreateTObjectInPlace,
                       APropWaterSoak::InitialiseClass, APropWaterSoak::DeinitialiseClass, 0x10000,
                       sizeof(APropWaterSoak), 16);

APropWaterSoak::~APropWaterSoak() {}
