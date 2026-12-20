// Stub written by tools/gen_class_stubs.py: only the registration of
// class AOBBTests: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AOBBTests {
    TDECLARE_CLASS();

public:
    AOBBTests() __asm__("fn_7F085FE8");

    TUINT8 m_aUnk[0x4];
};

TClass *AOBBTests::GetClass() const { return &ms_oClass; }
TObject *AOBBTests::CreateTObject() { return (TObject *)new AOBBTests(); }
TObject *AOBBTests::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AOBBTests(); }
void AOBBTests::InitialiseClass() {}
void AOBBTests::DeinitialiseClass() {}
TClass AOBBTests::ms_oClass("AOBBTests", &TObject::ms_oClass, AOBBTests::CreateTObject, AOBBTests::CreateTObjectInPlace,
                       AOBBTests::InitialiseClass, AOBBTests::DeinitialiseClass, 0x0,
                       sizeof(AOBBTests), 4);
