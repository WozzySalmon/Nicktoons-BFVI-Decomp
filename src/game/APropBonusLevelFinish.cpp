// Unit 0x7F137E34-0x7F138104: APropBonusLevelFinish, a bonus level's finish line.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AInvisibleEntity.h"
#include "game/AEntityParams.h"
#include "game/ABonusGame.h"
#include "game/ATriggerUtil.h"

class APropBonusLevelFinish : public AInvisibleEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    APropBonusLevelFinish();
    virtual ~APropBonusLevelFinish();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT m_iSection;  // 0xB0
    TINT m_iDisabled;    // 0xB4
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *APropBonusLevelFinish::GetClass() const { return &ms_oClass; }
TObject *APropBonusLevelFinish::CreateTObject() { return (TObject *)new APropBonusLevelFinish(); }
TObject *APropBonusLevelFinish::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropBonusLevelFinish(); }
void APropBonusLevelFinish::InitialiseClass() {}
void APropBonusLevelFinish::DeinitialiseClass() {}
TClass APropBonusLevelFinish::ms_oClass("APropBonusLevelFinish", &AInvisibleEntity::ms_oClass, APropBonusLevelFinish::CreateTObject, APropBonusLevelFinish::CreateTObjectInPlace,
                       APropBonusLevelFinish::InitialiseClass, APropBonusLevelFinish::DeinitialiseClass, 0x10000,
                       sizeof(APropBonusLevelFinish), 16);

APropBonusLevelFinish::APropBonusLevelFinish()
    : m_iSection(0), m_iDisabled(0)
{
}

APropBonusLevelFinish::~APropBonusLevelFinish() {}

void APropBonusLevelFinish::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
    a_pProperties->GetValue(&m_iSection, "Section");
}

void APropBonusLevelFinish::PostCreate()
{
    ATriggerUtil::PostCreate();
}

void APropBonusLevelFinish::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if ((a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched || a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) && m_iDisabled == 0)
        ABonusGame::ms_pSingleton->EndRound(a_pEntity, a_rPacket.m_iMessage);
}

TFLOAT APropBonusLevelFinish::UnkStripped() { return -1.0f; }
