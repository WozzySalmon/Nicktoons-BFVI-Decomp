// Unit 0x7F0DDD48-0x7F0DE2E8: ATurfMonster, a platform that hurts.
#include <new>
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AProjectileManager.h"
#include "game/ATurfMonster.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F1636E4.h"
#include "game/TUnk80135530.h"
#include "toshi/TMemory.h"

TDEFINE_CLASS(ATurfMonster, APropPlatform, 0x10000, 16);

ATurfMonster::ATurfMonster()
    : m_iPlatformNode(-1)
{
}

ATurfMonster::~ATurfMonster() {}

void ATurfMonster::Unk7F0C27F8() {}

void ATurfMonster::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    APropPlatform::Unk7F0C23A4(a_pProperties);
    AProjectileManager::GetSingleton()->InitPool(6, 4);
    TBOOL bPlantTurret = TFALSE;
    a_pProperties->Unk7F0C8EF8(&bPlantTurret, "PlantTurret");
    m_uiPlatformFlags &= ~(PLATFORMFLAG_Mat | PLATFORMFLAG_Oscillate);
    m_uiPlatformFlags |= PLATFORMFLAG_UnbalancePlayers;
}

void ATurfMonster::Unk7F0C27F4()
{
    APropPlatform::Unk7F0C27F4();
    Unk7F0C2284(*GetData()->m_pvHalfSize);
    m_iPlatformNode = Unk7F0C2918()->m_pModelInstance->GetNode("ch_PlatformLocator");
    Unk7F0CB134(m_iAnimIdle, 0.0f, 0.15f, 1.0f, 1.0f);
}

void ATurfMonster::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    APropPlatform::Unk7F0C210C(a_fDeltaTime);
    if ((GetFlags() & 0xE00) == 0x800)
        HitEntities();
}

void ATurfMonster::HitEntities()
{
    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(GetPosition(), GetData()->m_fHitRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        if ((pEntity->GetFlags() & 0x10) || pEntity->IsFlagged(0x20) || pEntity->IsFlagged(0x10000)) {
            // y points down.
            if (pEntity->GetPosition().y - GetPosition().y > -1.5f) {
                TUnk7F1636E4 oHit;
                oHit.m_iUnk00 = 27;
                oHit.m_iDamage = GetData()->m_iDamage;
                oHit.m_iRecoil = GetData()->m_iRecoil;
                oHit.m_vPosition = GetPosition();
                oHit.m_vDirection = GetPosition() - pEntity->GetPosition();
                AEntityIOPacket oPacket(7);
                oPacket.m_pUnk4 = &oHit;
                pEntity->HandleEntityIO(this, oPacket);
            }
        }
    }
}

void ATurfMonster::Unk7F0C27F0(TINT a_iLOD)
{
    APropPlatform::Unk7F0C27F0(a_iLOD);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ATurfMonster_Stripped()
{
    return -1.0f;
}
