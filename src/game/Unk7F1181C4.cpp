// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASquidward: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AVisibleEntity : public TObject {
public:
    virtual ~AVisibleEntity();
    static TClass ms_oClass;
};

class ASquidward : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~ASquidward();

    ASquidward() __asm__("fn_7F118234");

    TUINT8 m_aUnk[0x11c];
};

TClass *ASquidward::GetClass() const { return &ms_oClass; }
TObject *ASquidward::CreateTObject() { return (TObject *)new ASquidward(); }
TObject *ASquidward::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASquidward(); }
void ASquidward::InitialiseClass() {}
void ASquidward::DeinitialiseClass() {}
TClass ASquidward::ms_oClass("ASquidward", &AVisibleEntity::ms_oClass, ASquidward::CreateTObject, ASquidward::CreateTObjectInPlace,
                       ASquidward::InitialiseClass, ASquidward::DeinitialiseClass, 0x10000,
                       sizeof(ASquidward), 16);

ASquidward::~ASquidward() {}
