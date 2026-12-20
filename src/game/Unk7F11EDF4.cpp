// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCheckpoint: the TClass object, GetClass, the functions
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

class APropCheckpoint : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropCheckpoint();

    APropCheckpoint() __asm__("fn_7F11EE64");

    TUINT8 m_aUnk[0xac];
};

TClass *APropCheckpoint::GetClass() const { return &ms_oClass; }
TObject *APropCheckpoint::CreateTObject() { return (TObject *)new APropCheckpoint(); }
TObject *APropCheckpoint::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCheckpoint(); }
void APropCheckpoint::InitialiseClass() {}
void APropCheckpoint::DeinitialiseClass() {}
TClass APropCheckpoint::ms_oClass("APropCheckpoint", &AInvisibleEntity::ms_oClass, APropCheckpoint::CreateTObject, APropCheckpoint::CreateTObjectInPlace,
                       APropCheckpoint::InitialiseClass, APropCheckpoint::DeinitialiseClass, 0x10000,
                       sizeof(APropCheckpoint), 16);

APropCheckpoint::~APropCheckpoint() {}
