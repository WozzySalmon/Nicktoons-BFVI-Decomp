// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWanda: the TClass object, GetClass, the functions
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

class AWanda : public AFairy {
    TDECLARE_CLASS();

public:
    virtual ~AWanda();

    AWanda() __asm__("fn_7F118920");

    TUINT8 m_aUnk[0x16c];
};

TClass *AWanda::GetClass() const { return &ms_oClass; }
TObject *AWanda::CreateTObject() { return (TObject *)new AWanda(); }
TObject *AWanda::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWanda(); }
void AWanda::InitialiseClass() {}
void AWanda::DeinitialiseClass() {}
TClass AWanda::ms_oClass("AWanda", &AFairy::ms_oClass, AWanda::CreateTObject, AWanda::CreateTObjectInPlace,
                       AWanda::InitialiseClass, AWanda::DeinitialiseClass, 0x10000,
                       sizeof(AWanda), 16);

AWanda::~AWanda() {}
