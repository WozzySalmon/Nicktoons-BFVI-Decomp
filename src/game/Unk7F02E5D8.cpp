// Stub written by tools/gen_class_stubs.py: only the registration of
// class AScriptedCamera: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AScriptedCamera {
    TDECLARE_CLASS();

public:
    AScriptedCamera() __asm__("fn_7F02E648");

    TUINT8 m_aUnk[0x31c];
};

TClass *AScriptedCamera::GetClass() const { return &ms_oClass; }
TObject *AScriptedCamera::CreateTObject() { return (TObject *)new AScriptedCamera(); }
TObject *AScriptedCamera::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AScriptedCamera(); }
void AScriptedCamera::InitialiseClass() {}
void AScriptedCamera::DeinitialiseClass() {}
TClass AScriptedCamera::ms_oClass("AScriptedCamera", &TObject::ms_oClass, AScriptedCamera::CreateTObject, AScriptedCamera::CreateTObjectInPlace,
                       AScriptedCamera::InitialiseClass, AScriptedCamera::DeinitialiseClass, 0x10000,
                       sizeof(AScriptedCamera), 16);
