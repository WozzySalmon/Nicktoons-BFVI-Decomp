// Unit 0x7F0DDD48-0x7F0DE2E8: ATurfMonster, a platform that hurts.
#include <new>
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AProjectileManager.h"
#include "game/ATurfMonster.h"
#include "game/AEntityParams.h"
#include "game/AAttackMessage.h"
#include "game/AEntityHash.h"
#include "toshi/TMemory.h"

TDEFINE_CLASS(ATurfMonster, APropPlatform, 0x10000, 16);

ATurfMonster::ATurfMonster()
    : m_iPlatformNode(-1)
{
}

ATurfMonster::~ATurfMonster() {}

void ATurfMonster::OnDataLoad() {}

void ATurfMonster::ProcessParams(AEntityParams *a_pProperties)
{
    APropPlatform::ProcessParams(a_pProperties);
    AProjectileManager::GetSingleton()->InitPool(6, 4);
    TBOOL bPlantTurret = TFALSE;
    a_pProperties->GetBoolValue(&bPlantTurret, "PlantTurret");
    m_uiPlatformFlags &= ~(PLATFORMFLAG_Mat | PLATFORMFLAG_Oscillate);
    m_uiPlatformFlags |= PLATFORMFLAG_UnbalancePlayers;
}

void ATurfMonster::PostCreate()
{
    APropPlatform::PostCreate();
    SetBBox(*GetData()->m_pvHalfSize);
    m_iPlatformNode = GetModelComponent()->m_pModelInstance->GetNode("ch_PlatformLocator");
    AddManualAnimation(m_iAnimIdle, 0.0f, 0.15f, 1.0f, 1.0f);
}

void ATurfMonster::Tick(TFLOAT a_fDeltaTime)
{
    APropPlatform::Tick(a_fDeltaTime);
    if ((GetFlags() & 0xE00) == 0x800)
        HitEntities();
}

void ATurfMonster::HitEntities()
{
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), GetData()->m_fHitRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        if ((pEntity->GetFlags() & 0x10) || pEntity->IsFlagged(0x20) || pEntity->IsFlagged(0x10000)) {
            // y points down.
            if (pEntity->GetPosition().y - GetPosition().y > -1.5f) {
                AAttackMessage oHit;
                oHit.m_eType = 27;
                oHit.m_iDamage = GetData()->m_iDamage;
                oHit.m_iRecoil = GetData()->m_iRecoil;
                oHit.m_vPosition = GetPosition();
                oHit.m_vDirection = GetPosition() - pEntity->GetPosition();
                AEntityIOPacket oPacket(7);
                oPacket.m_pData = &oHit;
                pEntity->HandleEntityIO(this, oPacket);
            }
        }
    }
}

void ATurfMonster::OnLODChanging(TINT a_iLOD)
{
    APropPlatform::OnLODChanging(a_iLOD);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ATurfMonster_Stripped()
{
    return -1.0f;
}
