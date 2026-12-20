// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATucker: the TClass object, GetClass, the functions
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

class ATucker : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~ATucker();

    ATucker() __asm__("fn_7F118448");

    TUINT8 m_aUnk[0x11c];
};

TClass *ATucker::GetClass() const { return &ms_oClass; }
TObject *ATucker::CreateTObject() { return (TObject *)new ATucker(); }
TObject *ATucker::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATucker(); }
void ATucker::InitialiseClass() {}
void ATucker::DeinitialiseClass() {}
TClass ATucker::ms_oClass("ATucker", &AVisibleEntity::ms_oClass, ATucker::CreateTObject, ATucker::CreateTObjectInPlace,
                       ATucker::InitialiseClass, ATucker::DeinitialiseClass, 0x10000,
                       sizeof(ATucker), 16);

ATucker::~ATucker() {}
