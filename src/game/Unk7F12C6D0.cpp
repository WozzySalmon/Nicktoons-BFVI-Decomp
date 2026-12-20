// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropVolume: the TClass object, GetClass, the functions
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

class APropVolume : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropVolume();

    APropVolume() __asm__("fn_7F12C740");

    TUINT8 m_aUnk[0xbc];
};

TClass *APropVolume::GetClass() const { return &ms_oClass; }
TObject *APropVolume::CreateTObject() { return (TObject *)new APropVolume(); }
TObject *APropVolume::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropVolume(); }
void APropVolume::InitialiseClass() {}
void APropVolume::DeinitialiseClass() {}
TClass APropVolume::ms_oClass("APropVolume", &AInvisibleEntity::ms_oClass, APropVolume::CreateTObject, APropVolume::CreateTObjectInPlace,
                       APropVolume::InitialiseClass, APropVolume::DeinitialiseClass, 0x10000,
                       sizeof(APropVolume), 16);

APropVolume::~APropVolume() {}
