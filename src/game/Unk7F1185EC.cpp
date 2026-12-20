// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACosmo: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AFairy : public TObject {
public:
    virtual ~AFairy();
    static TClass ms_oClass;
};

class ACosmo : public AFairy {
    TDECLARE_CLASS();

public:
    virtual ~ACosmo();

    ACosmo() __asm__("fn_7F11865C");

    TUINT8 m_aUnk[0x15c];
};

TClass *ACosmo::GetClass() const { return &ms_oClass; }
TObject *ACosmo::CreateTObject() { return (TObject *)new ACosmo(); }
TObject *ACosmo::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACosmo(); }
void ACosmo::InitialiseClass() {}
void ACosmo::DeinitialiseClass() {}
TClass ACosmo::ms_oClass("ACosmo", &AFairy::ms_oClass, ACosmo::CreateTObject, ACosmo::CreateTObjectInPlace,
                       ACosmo::InitialiseClass, ACosmo::DeinitialiseClass, 0x10000,
                       sizeof(ACosmo), 16);

ACosmo::~ACosmo() {}
