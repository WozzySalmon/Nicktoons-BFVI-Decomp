// Unit game/Unk7F130194: class APropAIBarrier.
#include <new>
#include "game/AInvisibleEntity.h"
#include "game/TUnk7F069E78.h"

class APropAIBarrier : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropAIBarrier();

    APropAIBarrier();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket);

    TBOOL m_bBlockNPC;
    TBOOL m_bBlockEnemies;
    TUINT8 m_aUnkA8[8];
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
    m_pFlags->m_uFlags |= 0x4000;
}

APropAIBarrier::~APropAIBarrier() {}

void APropAIBarrier::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    ABaseEntity::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C8EF8(&m_bBlockNPC, "BlockNPC");
    a_pProperties->Unk7F0C8EF8(&m_bBlockEnemies, "BlockEnemies");

    TINT iFlags = 0;
    if (m_bBlockNPC != TFALSE)
        iFlags = 1;
    if (m_bBlockEnemies != TFALSE)
        iFlags |= 2;

    Unk7F0C2974()->m_iUnk8C = iFlags;
}

void APropAIBarrier::HandleEntityIO(ABaseEntity *, const AEntityIOPacket &) {}

TFLOAT APropAIBarrier::UnkStripped() { return -1.0f; }
