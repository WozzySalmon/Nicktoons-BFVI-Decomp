// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWildBoar: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    static TClass ms_oClass;
};

class AWildBoar : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~AWildBoar();

    AWildBoar() __asm__("fn_7F141674");

    TUINT8 m_aUnk[0x20c];
};

TClass *AWildBoar::GetClass() const { return &ms_oClass; }
TObject *AWildBoar::CreateTObject() { return (TObject *)new AWildBoar(); }
TObject *AWildBoar::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWildBoar(); }
void AWildBoar::InitialiseClass() {}
void AWildBoar::DeinitialiseClass() {}
TClass AWildBoar::ms_oClass("AWildBoar", &AEnemy::ms_oClass, AWildBoar::CreateTObject, AWildBoar::CreateTObjectInPlace,
                       AWildBoar::InitialiseClass, AWildBoar::DeinitialiseClass, 0x10000,
                       sizeof(AWildBoar), 16);

AWildBoar::~AWildBoar() {}
