// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropClimbable: the TClass object, GetClass, the functions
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

class APropClimbable : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropClimbable();

    APropClimbable() __asm__("fn_7F11F140");

    TUINT8 m_aUnk[0xac];
};

TClass *APropClimbable::GetClass() const { return &ms_oClass; }
TObject *APropClimbable::CreateTObject() { return (TObject *)new APropClimbable(); }
TObject *APropClimbable::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropClimbable(); }
void APropClimbable::InitialiseClass() {}
void APropClimbable::DeinitialiseClass() {}
TClass APropClimbable::ms_oClass("APropClimbable", &AInvisibleEntity::ms_oClass, APropClimbable::CreateTObject, APropClimbable::CreateTObjectInPlace,
                       APropClimbable::InitialiseClass, APropClimbable::DeinitialiseClass, 0x10000,
                       sizeof(APropClimbable), 16);

APropClimbable::~APropClimbable() {}
