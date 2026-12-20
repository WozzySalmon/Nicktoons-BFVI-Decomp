// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVortexLookAt: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AInvisibleEntity {
public:
    static TClass ms_oClass;
};

class AVortexLookAt {
    TDECLARE_CLASS();

public:
    AVortexLookAt() __asm__("fn_7F1646D4");

    TUINT8 m_aUnk[0xbc];
};

TClass *AVortexLookAt::GetClass() const { return &ms_oClass; }
TObject *AVortexLookAt::CreateTObject() { return (TObject *)new AVortexLookAt(); }
TObject *AVortexLookAt::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVortexLookAt(); }
void AVortexLookAt::InitialiseClass() {}
void AVortexLookAt::DeinitialiseClass() {}
TClass AVortexLookAt::ms_oClass("AVortexLookAt", &AInvisibleEntity::ms_oClass, AVortexLookAt::CreateTObject, AVortexLookAt::CreateTObjectInPlace,
                       AVortexLookAt::InitialiseClass, AVortexLookAt::DeinitialiseClass, 0x10000,
                       sizeof(AVortexLookAt), 16);
