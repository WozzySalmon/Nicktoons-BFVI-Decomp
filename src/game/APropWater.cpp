// Unit 0x7F12CCEC-0x7F12D094: APropWater, water that harms what touches it.
#include <new>
#include "toshi/TClass.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/ABob.h"
#include "game/AEntityIOPacket.h"
#include "game/AInvisibleEntity.h"
#include "game/AEntityParams.h"
#include "game/ATurretBob.h"
#include "game/AEntityFactory.h"
#include "game/AEntityFlags.h"

class APropWater : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropWater();
    virtual ~APropWater();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProps);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual TBOOL IsInteractable() { return TTRUE; }
    virtual TFLOAT GetInteractionRadius();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TBOOL m_bOn;         // 0xA0
    TFLOAT m_fElevation; // 0xA4
};

// The turret that SpongeBob turns into.
extern ABaseEntity *lbl_801355A0 __asm__("lbl_801355A0");

TClass *APropWater::GetClass() const { return &ms_oClass; }
TObject *APropWater::CreateTObject() { return (TObject *)new APropWater(); }
TObject *APropWater::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropWater(); }
void APropWater::InitialiseClass() {}
void APropWater::DeinitialiseClass() {}
TClass APropWater::ms_oClass("APropWater", &AInvisibleEntity::ms_oClass, APropWater::CreateTObject, APropWater::CreateTObjectInPlace,
                       APropWater::InitialiseClass, APropWater::DeinitialiseClass, 0x10000,
                       sizeof(APropWater), 16);

APropWater::APropWater()
    : m_bOn(TTRUE), m_fElevation(0.0f)
{
}

APropWater::~APropWater()
{
    lbl_801355A0 = TNULL;
}

void APropWater::ProcessParams(AEntityParams *a_pProps)
{
    TFLOAT fElevation;
    a_pProps->GetFloat(&fElevation, "Elevation");
    m_fElevation = fElevation * 0.017453294f;
    m_pFlags->m_uFlags |= 0x200000;
}

void APropWater::PostCreate()
{
    if (lbl_801355A0 == TNULL)
        lbl_801355A0 = AEntityFactory::ms_pSingleton->CreateEntity("ATurretBob");
}

void APropWater::Tick(TFLOAT a_fDeltaTime)
{
    AInvisibleEntity::Tick(a_fDeltaTime);
}

void APropWater::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    AInvisibleEntity *pEntity = (AInvisibleEntity *)a_pEntity;
    if (a_rPacket.m_iMessage == 2) {
        if (pEntity->IsA(&ABob::ms_oClass) && m_bOn == TTRUE) {
            ATurretBobStart oData;
            oData.m_fPitch = m_fElevation;
            oData.m_pTurret = lbl_801355A0;
            pEntity->HandleEntityIO((ABaseEntity *)(TObject *)this, AEntityIOPacket(28, &oData));
        }
    } else if (a_rPacket.m_iMessage == 1) {
        m_bOn ^= 1;
    }
}

TFLOAT APropWater::GetInteractionRadius()
{
    return m_oVec50.MagnitudeXZ();
}

TFLOAT APropWater::UnkStripped() { return -1.0f; }
