// Unit 0x7F15BB6C: AProjectileVortexOozeBall, thrown by the vortex monster.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AProjectileVortexOozeBall.h"
#include "game/APlayerEntity.h"
#include "game/APropCatapult.h"
#include "game/AVortexMonster.h"
#include "game/AEntityHash.h"

TDEFINE_CLASS(AProjectileVortexOozeBall, AGenericProjectile, 0x10000, 16);

AProjectileVortexOozeBall::AProjectileVortexOozeBall()
    : AGenericProjectile(0x15, new AProjectileSphereCollision(this, 0.5f, -0x93, 0)),
      m_vTarget(TVector4::VEC_ZERO)
{
}

AProjectileVortexOozeBall::~AProjectileVortexOozeBall() {}

void AProjectileVortexOozeBall::SetRadius(TFLOAT a_fRadius)
{
    ((AProjectileSphereCollision *)m_pCollision)->m_fRadius = a_fRadius;
}

void AProjectileVortexOozeBall::OnHitWorld(AProjectileHit *a_pHit)
{
    TVector4 vTarget = m_vTarget;
    ((AVortexMonster *)m_pOwner)->CreateEnemy(vTarget);

    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(
        m_vPosition, 1.5f, &uiCount, TNULL, 1, 0x1f4, 0, 1);

    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        if (pEntity->GetCollisionObject() == TNULL)
            continue;
        TUINT uiFlags = pEntity->GetFlags();
        if (!(uiFlags & 0x10)) {
            if (!(uiFlags & 0x8))
                continue;
        }
        if (pEntity->IsA(&APlayerEntity::ms_oClass)) {
            APlayerEntity *pPlayer = (APlayerEntity *)pEntity;
            if (pPlayer->IsInCatapult()) {
                TObject *pProp = pPlayer->m_pUsable;
                if (pProp->IsA(&APropCatapult::ms_oClass))
                    ((APropCatapult *)pProp)->Release();
            }
        }
        Damage(pEntity);
    }

    Deactivate(1);
}

void AProjectileVortexOozeBall::OnHitPlayer(AProjectileHit *a_pHit)
{
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(
        m_vPosition, 1.5f, &uiCount, TNULL, 1, 0x1f4, 0, 1);

    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        if (pEntity->GetCollisionObject() == TNULL)
            continue;
        TUINT uiFlags = pEntity->GetFlags();
        if (!(uiFlags & 0x10)) {
            if (!(uiFlags & 0x8))
                continue;
        }
        if (pEntity->IsA(&APlayerEntity::ms_oClass)) {
            APlayerEntity *pPlayer = (APlayerEntity *)pEntity;
            if (pPlayer->IsInCatapult()) {
                TObject *pProp = pPlayer->m_pUsable;
                if (pProp->IsA(&APropCatapult::ms_oClass))
                    ((APropCatapult *)pProp)->Release();
            }
        }
        Damage(pEntity);
    }

    Deactivate(1);
}

TFLOAT AProjectileVortexOozeBall::UnkStripped() { return -1.0f; }
