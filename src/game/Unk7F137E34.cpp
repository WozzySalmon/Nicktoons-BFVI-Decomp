// Unit 0x7F137E34-0x7F138104: APropBonusLevelFinish, a bonus level's finish line.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AInvisibleEntity.h"
#include "game/AEntityParams.h"
#include "game/TUnk7F0CB7D4.h"

class APropBonusLevelFinish : public AInvisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    APropBonusLevelFinish();
    virtual ~APropBonusLevelFinish();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT m_iSection;  // 0xB0
    TINT m_iUnkB4;    // 0xB4
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

class TUnk801354FC {
public:
    void Unk7F0AFD6C(ABaseEntity *a_pEntity, TINT a_iUnk) __asm__("fn_7F0AFD6C");
};

extern TUnk801354FC *lbl_801354FC __asm__("lbl_801354FC");

TClass *APropBonusLevelFinish::GetClass() const { return &ms_oClass; }
TObject *APropBonusLevelFinish::CreateTObject() { return (TObject *)new APropBonusLevelFinish(); }
TObject *APropBonusLevelFinish::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropBonusLevelFinish(); }
void APropBonusLevelFinish::InitialiseClass() {}
void APropBonusLevelFinish::DeinitialiseClass() {}
TClass APropBonusLevelFinish::ms_oClass("APropBonusLevelFinish", &AInvisibleEntity::ms_oClass, APropBonusLevelFinish::CreateTObject, APropBonusLevelFinish::CreateTObjectInPlace,
                       APropBonusLevelFinish::InitialiseClass, APropBonusLevelFinish::DeinitialiseClass, 0x10000,
                       sizeof(APropBonusLevelFinish), 16);

APropBonusLevelFinish::APropBonusLevelFinish()
    : m_iSection(0), m_iUnkB4(0)
{
}

APropBonusLevelFinish::~APropBonusLevelFinish() {}

void APropBonusLevelFinish::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
    TUnk7F0CB7D4::ProcessParams(a_pProperties);
    a_pProperties->Unk7F0C8D90(&m_iSection, "Section");
}

void APropBonusLevelFinish::PostCreate()
{
    TUnk7F0CB7D4::PostCreate();
}

void APropBonusLevelFinish::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if ((a_rPacket.m_iUnk0 == 3 || a_rPacket.m_iUnk0 == 1) && m_iUnkB4 == 0)
        lbl_801354FC->Unk7F0AFD6C(a_pEntity, a_rPacket.m_iUnk0);
}

TFLOAT APropBonusLevelFinish::UnkStripped() { return -1.0f; }
