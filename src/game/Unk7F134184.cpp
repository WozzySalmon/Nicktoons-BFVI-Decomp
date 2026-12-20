// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropMusic: the TClass object, GetClass, the functions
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

class APropMusic : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropMusic();

    APropMusic() __asm__("fn_7F1341F4");

    TUINT8 m_aUnk[0xac];
};

TClass *APropMusic::GetClass() const { return &ms_oClass; }
TObject *APropMusic::CreateTObject() { return (TObject *)new APropMusic(); }
TObject *APropMusic::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropMusic(); }
void APropMusic::InitialiseClass() {}
void APropMusic::DeinitialiseClass() {}
TClass APropMusic::ms_oClass("APropMusic", &AInvisibleEntity::ms_oClass, APropMusic::CreateTObject, APropMusic::CreateTObjectInPlace,
                       APropMusic::InitialiseClass, APropMusic::DeinitialiseClass, 0x10000,
                       sizeof(APropMusic), 16);

APropMusic::~APropMusic() {}
