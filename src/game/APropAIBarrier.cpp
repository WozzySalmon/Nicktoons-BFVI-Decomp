// Unit game/APropAIBarrier: class APropAIBarrier.
#include <new>
#include "game/AInvisibleEntity.h"
#include "game/AEntityParams.h"

class APropAIBarrier : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropAIBarrier();

    APropAIBarrier();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket);

    TBOOL m_bBlockNPC;
    TBOOL m_bBlockEnemies;
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *APropAIBarrier::GetClass() const { return &ms_oClass; }
TObject *APropAIBarrier::CreateTObject() { return (TObject *)new APropAIBarrier(); }
TObject *APropAIBarrier::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropAIBarrier(); }
void APropAIBarrier::InitialiseClass() {}
void APropAIBarrier::DeinitialiseClass() {}
TClass APropAIBarrier::ms_oClass("APropAIBarrier", &AInvisibleEntity::ms_oClass, APropAIBarrier::CreateTObject, APropAIBarrier::CreateTObjectInPlace,
                       APropAIBarrier::InitialiseClass, APropAIBarrier::DeinitialiseClass, 0x10000,
                       sizeof(APropAIBarrier), 16);

APropAIBarrier::APropAIBarrier()
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
}

APropAIBarrier::~APropAIBarrier() {}

void APropAIBarrier::ProcessParams(AEntityParams *a_pProperties)
{
    ABaseEntity::ProcessParams(a_pProperties);
    a_pProperties->GetBoolValue(&m_bBlockNPC, "BlockNPC");
    a_pProperties->GetBoolValue(&m_bBlockEnemies, "BlockEnemies");

    TINT iFlags = 0;
    if (m_bBlockNPC != TFALSE)
        iFlags = 1;
    if (m_bBlockEnemies != TFALSE)
        iFlags |= 2;

    GetCollisionObject()->m_iGroups = iFlags;
}

void APropAIBarrier::HandleEntityIO(ABaseEntity *, const AEntityIOPacket &) {}

TFLOAT APropAIBarrier::UnkStripped() { return -1.0f; }
