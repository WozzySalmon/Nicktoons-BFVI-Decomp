// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSpawnPoint: the TClass object, GetClass, the functions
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

class APropSpawnPoint : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropSpawnPoint();

    APropSpawnPoint() __asm__("fn_7F1395F0");

    TUINT8 m_aUnk[0xac];
};

TClass *APropSpawnPoint::GetClass() const { return &ms_oClass; }
TObject *APropSpawnPoint::CreateTObject() { return (TObject *)new APropSpawnPoint(); }
TObject *APropSpawnPoint::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropSpawnPoint(); }
void APropSpawnPoint::InitialiseClass() {}
void APropSpawnPoint::DeinitialiseClass() {}
TClass APropSpawnPoint::ms_oClass("APropSpawnPoint", &AInvisibleEntity::ms_oClass, APropSpawnPoint::CreateTObject, APropSpawnPoint::CreateTObjectInPlace,
                       APropSpawnPoint::InitialiseClass, APropSpawnPoint::DeinitialiseClass, 0x10000,
                       sizeof(APropSpawnPoint), 16);

APropSpawnPoint::~APropSpawnPoint() {}
