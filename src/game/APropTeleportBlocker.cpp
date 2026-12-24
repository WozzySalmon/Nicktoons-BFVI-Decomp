// Registers class APropTeleportBlocker.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/APropTeleportBlocker.h"

TBOOL GetBoolValue(AEntityParams *a_pProperties, TINT *a_pValue, const char *a_pName) __asm__("GetBoolValue__13AEntityParamsPiPCc");

TClass *APropTeleportBlocker::GetClass() const { return &ms_oClass; }
TObject *APropTeleportBlocker::CreateTObject() { return (TObject *)new APropTeleportBlocker(); }
TObject *APropTeleportBlocker::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTeleportBlocker(); }
void APropTeleportBlocker::InitialiseClass() {}
void APropTeleportBlocker::DeinitialiseClass() {}
TClass APropTeleportBlocker::ms_oClass("APropTeleportBlocker", &AInvisibleEntity::ms_oClass, APropTeleportBlocker::CreateTObject, APropTeleportBlocker::CreateTObjectInPlace,
                       APropTeleportBlocker::InitialiseClass, APropTeleportBlocker::DeinitialiseClass, 0x0,
                       sizeof(APropTeleportBlocker), 16);

APropTeleportBlocker::APropTeleportBlocker()
    : m_iPreventTeleportIn(1)
    , m_iPreventTeleportOut(0)
{
}

APropTeleportBlocker::~APropTeleportBlocker() {}

void APropTeleportBlocker::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
    GetBoolValue(a_pProperties, &m_iPreventTeleportIn, "PreventTeleportIn");
    GetBoolValue(a_pProperties, &m_iPreventTeleportOut, "PreventTeleportOut");
}
