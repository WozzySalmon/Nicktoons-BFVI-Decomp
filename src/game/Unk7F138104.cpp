// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCoconukeTree: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProp {
public:
    static TClass ms_oClass;
};

class APropCoconukeTree {
    TDECLARE_CLASS();

public:
    APropCoconukeTree() __asm__("fn_7F138174");

    TUINT8 m_aUnk[0x15c];
};

TClass *APropCoconukeTree::GetClass() const { return &ms_oClass; }
TObject *APropCoconukeTree::CreateTObject() { return (TObject *)new APropCoconukeTree(); }
TObject *APropCoconukeTree::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCoconukeTree(); }
void APropCoconukeTree::InitialiseClass() {}
void APropCoconukeTree::DeinitialiseClass() {}
TClass APropCoconukeTree::ms_oClass("APropCoconukeTree", &AProp::ms_oClass, APropCoconukeTree::CreateTObject, APropCoconukeTree::CreateTObjectInPlace,
                       APropCoconukeTree::InitialiseClass, APropCoconukeTree::DeinitialiseClass, 0x10000,
                       sizeof(APropCoconukeTree), 16);
