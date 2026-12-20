// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropAIBarrier: the TClass object, GetClass, the functions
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

class APropAIBarrier : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropAIBarrier();

    APropAIBarrier() __asm__("fn_7F130204");

    TUINT8 m_aUnk[0xac];
};

TClass *APropAIBarrier::GetClass() const { return &ms_oClass; }
TObject *APropAIBarrier::CreateTObject() { return (TObject *)new APropAIBarrier(); }
TObject *APropAIBarrier::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropAIBarrier(); }
void APropAIBarrier::InitialiseClass() {}
void APropAIBarrier::DeinitialiseClass() {}
TClass APropAIBarrier::ms_oClass("APropAIBarrier", &AInvisibleEntity::ms_oClass, APropAIBarrier::CreateTObject, APropAIBarrier::CreateTObjectInPlace,
                       APropAIBarrier::InitialiseClass, APropAIBarrier::DeinitialiseClass, 0x10000,
                       sizeof(APropAIBarrier), 16);

APropAIBarrier::~APropAIBarrier() {}
