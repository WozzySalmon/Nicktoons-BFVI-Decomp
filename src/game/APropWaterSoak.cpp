// Unit game/APropWaterSoak: class APropWaterSoak.
#include <new>
#include "game/AInvisibleEntity.h"
#include "game/APlayerEntity.h"
#include "game/AEntityParams.h"

class APropWaterSoak : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropWaterSoak();

    APropWaterSoak();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TINT IsInteractable() { return TTRUE; }

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *APropWaterSoak::GetClass() const { return &ms_oClass; }
TObject *APropWaterSoak::CreateTObject() { return (TObject *)new APropWaterSoak(); }
TObject *APropWaterSoak::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropWaterSoak(); }
void APropWaterSoak::InitialiseClass() {}
void APropWaterSoak::DeinitialiseClass() {}
TClass APropWaterSoak::ms_oClass("APropWaterSoak", &AInvisibleEntity::ms_oClass, APropWaterSoak::CreateTObject, APropWaterSoak::CreateTObjectInPlace,
                       APropWaterSoak::InitialiseClass, APropWaterSoak::DeinitialiseClass, 0x10000,
                       sizeof(APropWaterSoak), 16);

APropWaterSoak::APropWaterSoak() {}

APropWaterSoak::~APropWaterSoak() {}

void APropWaterSoak::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
}

void APropWaterSoak::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Use) {
        if (a_pCaller->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
            ((APlayerEntity *)a_pCaller)->GetCharacter();
        }
    }
}

TFLOAT APropWaterSoak::UnkStripped() { return -1.0f; }
