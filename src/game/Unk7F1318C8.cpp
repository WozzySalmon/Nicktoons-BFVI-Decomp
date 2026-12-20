// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTeleportBlocker: the TClass object, GetClass, the functions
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

class APropTeleportBlocker : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropTeleportBlocker();

    APropTeleportBlocker() __asm__("fn_7F131938");

    TUINT8 m_aUnk[0xac];
};

TClass *APropTeleportBlocker::GetClass() const { return &ms_oClass; }
TObject *APropTeleportBlocker::CreateTObject() { return (TObject *)new APropTeleportBlocker(); }
TObject *APropTeleportBlocker::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTeleportBlocker(); }
void APropTeleportBlocker::InitialiseClass() {}
void APropTeleportBlocker::DeinitialiseClass() {}
TClass APropTeleportBlocker::ms_oClass("APropTeleportBlocker", &AInvisibleEntity::ms_oClass, APropTeleportBlocker::CreateTObject, APropTeleportBlocker::CreateTObjectInPlace,
                       APropTeleportBlocker::InitialiseClass, APropTeleportBlocker::DeinitialiseClass, 0x0,
                       sizeof(APropTeleportBlocker), 16);

APropTeleportBlocker::~APropTeleportBlocker() {}
