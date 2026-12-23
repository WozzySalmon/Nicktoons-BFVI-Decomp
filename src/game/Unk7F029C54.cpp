// Registers class AFreeCamera.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/ACamera.h"

class AFreeCamera : public ACamera {
    TDECLARE_CLASS();

public:
    virtual ~AFreeCamera();

    AFreeCamera() __asm__("fn_7F029EE0");

    TUINT8 m_aUnk300[0x10];
};

TClass *AFreeCamera::GetClass() const { return &ms_oClass; }
TObject *AFreeCamera::CreateTObject() { return (TObject *)new AFreeCamera(); }
TObject *AFreeCamera::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFreeCamera(); }
void AFreeCamera::InitialiseClass() {}
void AFreeCamera::DeinitialiseClass() {}
TClass AFreeCamera::ms_oClass("AFreeCamera", &ACamera::ms_oClass, AFreeCamera::CreateTObject, AFreeCamera::CreateTObjectInPlace,
                       AFreeCamera::InitialiseClass, AFreeCamera::DeinitialiseClass, 0x10001,
                       sizeof(AFreeCamera), 16);

AFreeCamera::~AFreeCamera() {}
