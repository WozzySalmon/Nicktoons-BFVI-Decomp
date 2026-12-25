// Unit 0x7F15AB5C-0x7F15B1A8: AProjectileSeedPod, which bursts where it lands.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AProjectileSeedPod.h"
#include "game/AEntityFlags.h"
#include "game/AAttackMessage.h"
#include "game/AEntityHash.h"

TClass *AProjectileSeedPod::GetClass() const { return &ms_oClass; }
TObject *AProjectileSeedPod::CreateTObject() { return new AProjectileSeedPod(0xB); }
TObject *AProjectileSeedPod::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileSeedPod(0xB); }
void AProjectileSeedPod::InitialiseClass() {}
void AProjectileSeedPod::DeinitialiseClass() {}
TClass AProjectileSeedPod::ms_oClass("AProjectileSeedPod", &AGenericProjectile::ms_oClass, AProjectileSeedPod::CreateTObject, AProjectileSeedPod::CreateTObjectInPlace,
                       AProjectileSeedPod::InitialiseClass, AProjectileSeedPod::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileSeedPod), 16);

AProjectileSeedPod::AProjectileSeedPod(TINT a_iType)
    : AGenericProjectile(a_iType, new AProjectileSphereCollision(this, 0.279f, -0x93, 0))
{
    m_fBurstRadius = 0.0f;
}

AProjectileSeedPod::~AProjectileSeedPod() {}

void AProjectileSeedPod::OnHitWorld(AProjectileHit *a_pHit)
{
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), m_fRadius, &uiCount, TNULL, 1, 500, 0, 1);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
        ABaseEntity *pOwner = m_pOwner;
        if (pOwner == pEntity || pEntity->GetCollisionObject() == TNULL)
            continue;
        // A player's pod bursts on enemies, an enemy's on players.
        if ((m_pOwner->GetFlags() & AEntityFlags::FLAG_Player) && !pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) && !pEntity->IsFlagged(AEntityFlags::FLAG_Boss))
            continue;
        if (m_pOwner->IsFlagged(AEntityFlags::FLAG_Enemy) && !(pEntity->GetFlags() & AEntityFlags::FLAG_Player))
            continue;
        TVector4 vDirection = pEntity->m_oMatrix.GetTranslation() - a_pHit->m_vPosition;
        TFLOAT fDistance = vDirection.Magnitude() - pEntity->m_fEntityRadius;
        if (fDistance > m_fRadius)
            continue;
        vDirection.NormaliseXZ();
        ASimpleAttackMessage oHit(GetPosition() + vDirection * fDistance, m_iDamage, m_iRecoil, vDirection, m_fBurstRadius);
        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_TrapAttack, &oHit);
        pEntity->HandleEntityIO(m_pOwner, oPacket);
    }
    Deactivate(1);
}

void AProjectileSeedPod::OnHitPlayer(AProjectileHit *a_pHit)
{
    TVector4 vDirection = a_pHit->m_pEntity->m_oMatrix.GetTranslation() - GetPosition();
    vDirection.NormaliseXZ();
    ASimpleAttackMessage oHit(GetPosition(), m_iDamage, m_iRecoil, vDirection, m_fBurstRadius);
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_TrapAttack, &oHit);
    a_pHit->m_pEntity->HandleEntityIO(m_pOwner, oPacket);
    Deactivate(1);
}

TFLOAT AProjectileSeedPod::UnkStripped() { return -1.0f; }
