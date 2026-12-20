// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGameCamera: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ACamera {
public:
    static TClass ms_oClass;
};

class AGameCamera {
    TDECLARE_CLASS();

public:
    AGameCamera() __asm__("fn_7F02A7A8");

    TUINT8 m_aUnk[0x57c];
};

TClass *AGameCamera::GetClass() const { return &ms_oClass; }
TObject *AGameCamera::CreateTObject() { return (TObject *)new AGameCamera(); }
TObject *AGameCamera::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGameCamera(); }
void AGameCamera::InitialiseClass() {}
void AGameCamera::DeinitialiseClass() {}
TClass AGameCamera::ms_oClass("AGameCamera", &ACamera::ms_oClass, AGameCamera::CreateTObject, AGameCamera::CreateTObjectInPlace,
                       AGameCamera::InitialiseClass, AGameCamera::DeinitialiseClass, 0x10000,
                       sizeof(AGameCamera), 16);
