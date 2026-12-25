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
ABaseEntity *g_pTurretBob = TNULL;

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
    g_pTurretBob = TNULL;
}

void APropWater::ProcessParams(AEntityParams *a_pProps)
{
    TFLOAT fElevation;
    a_pProps->GetFloat(&fElevation, "Elevation");
    m_fElevation = fElevation * 0.017453294f;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Water;
}

void APropWater::PostCreate()
{
    if (g_pTurretBob == TNULL)
        g_pTurretBob = AEntityFactory::ms_pSingleton->CreateEntity("ATurretBob");
}

void APropWater::Tick(TFLOAT a_fDeltaTime)
{
    AInvisibleEntity::Tick(a_fDeltaTime);
}

void APropWater::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    AInvisibleEntity *pEntity = (AInvisibleEntity *)a_pEntity;
    if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Use) {
        if (pEntity->IsA(&ABob::ms_oClass) && m_bOn == TTRUE) {
            ATurretBobStart oData;
            oData.m_fPitch = m_fElevation;
            oData.m_pTurret = g_pTurretBob;
            pEntity->HandleEntityIO((ABaseEntity *)(TObject *)this, AEntityIOPacket(AEntityIOPacket::MESSAGE_StartTurret, &oData));
        }
    } else if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        m_bOn ^= 1;
    }
}

TFLOAT APropWater::GetInteractionRadius()
{
    return m_oVec50.MagnitudeXZ();
}

TFLOAT APropWater::UnkStripped() { return -1.0f; }
