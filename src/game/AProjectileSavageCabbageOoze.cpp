// Unit 0x7F15A74C-0x7F15AB5C: AProjectileSavageCabbageOoze, which hurts
// everything around the place it hits.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AGenericProjectile.h"
#include "game/AAttackMessage.h"
#include "game/AEntityHash.h"

// The entity that fires it.
class TUnk7F15A74COwner : public ABaseEntity {
public:
    TUINT8 m_aUnk90[0x478 - 0x90];
    TINT m_iDamage; // 0x478
    TINT m_iRecoil; // 0x47C
};

class AProjectileSavageCabbageOoze : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileSavageCabbageOoze();
    virtual ~AProjectileSavageCabbageOoze();
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TFLOAT m_fBlastRadius; // 0x2E0
};

TDEFINE_CLASS(AProjectileSavageCabbageOoze, AGenericProjectile, 0x10000, 16);

AProjectileSavageCabbageOoze::AProjectileSavageCabbageOoze()
    : AGenericProjectile(22, new AProjectileSphereCollision(this, 0.279f, -0x93, 0))
{
    m_fBlastRadius = 2.0f;
}

AProjectileSavageCabbageOoze::~AProjectileSavageCabbageOoze() {}

void AProjectileSavageCabbageOoze::OnHitWorld(AProjectileHit *a_pHit)
{
    Deactivate(1);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(m_vPosition, m_fBlastRadius, &uiCount, TNULL, 1, 500, 0, 1);
    AEntityIOPacket oPacket(6, TNULL);
    for (TUINT32 i = 0; i < uiCount; i++) {
        AAttackMessage oHit(0, m_vPosition, ((TUnk7F15A74COwner *)m_pOwner)->m_iDamage, ((TUnk7F15A74COwner *)m_pOwner)->m_iRecoil, TVector4::VEC_ZERO, 0);
        oPacket.m_pData = &oHit;
        pResults[i].m_pEntity->HandleEntityIO(m_pOwner, oPacket);
    }
}

void AProjectileSavageCabbageOoze::OnHitPlayer(AProjectileHit *a_pHit)
{
    Deactivate(1);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(m_vPosition, m_fBlastRadius, &uiCount, TNULL, 1, 500, 0, 1);
    AEntityIOPacket oPacket(6, TNULL);
    for (TUINT32 i = 0; i < uiCount; i++) {
        AAttackMessage oHit(0, m_vPosition, ((TUnk7F15A74COwner *)m_pOwner)->m_iDamage, ((TUnk7F15A74COwner *)m_pOwner)->m_iRecoil, TVector4::VEC_ZERO, 0);
        oPacket.m_pData = &oHit;
        pResults[i].m_pEntity->HandleEntityIO(m_pOwner, oPacket);
    }
}

TFLOAT AProjectileSavageCabbageOoze::UnkStripped() { return -1.0f; }
