// Registers class APropTeleportBlocker.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/APropTeleportBlocker.h"

TBOOL fn_7F0C8EF8(TUnk7F069E78 *a_pProperties, TINT *a_pValue, const char *a_pName) __asm__("Unk7F0C8EF8__12TUnk7F069E78PiPCc");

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

void APropTeleportBlocker::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AInvisibleEntity::Unk7F0C23A4(a_pProperties);
    fn_7F0C8EF8(a_pProperties, &m_iPreventTeleportIn, "PreventTeleportIn");
    fn_7F0C8EF8(a_pProperties, &m_iPreventTeleportOut, "PreventTeleportOut");
}
