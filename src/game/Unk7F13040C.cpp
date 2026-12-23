// Unit game/Unk7F13040C: class APropWaterSoak.
#include <new>
#include "game/AInvisibleEntity.h"
#include "game/APlayerEntity.h"
#include "game/TUnk7F069E78.h"

class APropWaterSoak : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropWaterSoak();

    APropWaterSoak();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TINT Unk7F0C2990() { return TTRUE; }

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

void APropWaterSoak::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AInvisibleEntity::Unk7F0C23A4(a_pProperties);
}

void APropWaterSoak::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iUnk0 == 2) {
        if (a_pCaller->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
            ((APlayerEntity *)a_pCaller)->Unk80();
        }
    }
}

TFLOAT APropWaterSoak::UnkStripped() { return -1.0f; }
