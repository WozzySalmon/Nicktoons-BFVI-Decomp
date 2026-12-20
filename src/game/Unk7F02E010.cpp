// Stub written by tools/gen_class_stubs.py: only the registration of
// class AMovePCCamera: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AFreeCamera : public TObject {
public:
    virtual ~AFreeCamera();
    static TClass ms_oClass;
};

class AMovePCCamera : public AFreeCamera {
    TDECLARE_CLASS();

public:
    virtual ~AMovePCCamera();

    AMovePCCamera() __asm__("fn_7F02E080");

    TUINT8 m_aUnk[0x31c];
};

TClass *AMovePCCamera::GetClass() const { return &ms_oClass; }
TObject *AMovePCCamera::CreateTObject() { return (TObject *)new AMovePCCamera(); }
TObject *AMovePCCamera::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AMovePCCamera(); }
void AMovePCCamera::InitialiseClass() {}
void AMovePCCamera::DeinitialiseClass() {}
TClass AMovePCCamera::ms_oClass("AMovePCCamera", &AFreeCamera::ms_oClass, AMovePCCamera::CreateTObject, AMovePCCamera::CreateTObjectInPlace,
                       AMovePCCamera::InitialiseClass, AMovePCCamera::DeinitialiseClass, 0x10000,
                       sizeof(AMovePCCamera), 16);

AMovePCCamera::~AMovePCCamera() {}
