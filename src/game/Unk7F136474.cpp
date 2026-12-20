// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropDestination: the TClass object, GetClass, the functions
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

class APropDestination : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropDestination();

    APropDestination() __asm__("fn_7F1364E4");

    TUINT8 m_aUnk[0xac];
};

TClass *APropDestination::GetClass() const { return &ms_oClass; }
TObject *APropDestination::CreateTObject() { return (TObject *)new APropDestination(); }
TObject *APropDestination::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDestination(); }
void APropDestination::InitialiseClass() {}
void APropDestination::DeinitialiseClass() {}
TClass APropDestination::ms_oClass("APropDestination", &AInvisibleEntity::ms_oClass, APropDestination::CreateTObject, APropDestination::CreateTObjectInPlace,
                       APropDestination::InitialiseClass, APropDestination::DeinitialiseClass, 0x10000,
                       sizeof(APropDestination), 16);

APropDestination::~APropDestination() {}
