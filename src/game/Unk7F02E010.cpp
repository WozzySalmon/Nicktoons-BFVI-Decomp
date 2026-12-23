// Registers class AMovePCCamera.
// Partly decompiled: its fields are still placeholders of the right size.
#include <new>
#include "game/AMovePCCamera.h"

TClass *AMovePCCamera::GetClass() const { return &ms_oClass; }
TObject *AMovePCCamera::CreateTObject() { return (TObject *)new AMovePCCamera(); }
TObject *AMovePCCamera::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AMovePCCamera(); }
void AMovePCCamera::InitialiseClass() {}
void AMovePCCamera::DeinitialiseClass() {}
TClass AMovePCCamera::ms_oClass("AMovePCCamera", &AFreeCamera::ms_oClass, AMovePCCamera::CreateTObject, AMovePCCamera::CreateTObjectInPlace,
                       AMovePCCamera::InitialiseClass, AMovePCCamera::DeinitialiseClass, 0x10000,
                       sizeof(AMovePCCamera), 16);

AMovePCCamera::~AMovePCCamera() {}
