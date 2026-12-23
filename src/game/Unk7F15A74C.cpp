// Unit 0x7F15A74C-0x7F15AB5C: AProjectileSavageCabbageOoze, which hurts
// everything around the place it hits.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AGenericProjectile.h"
#include "game/TUnk7F15C758.h"
#include "game/TUnk7F1636E4.h"
#include "game/TUnk80135530.h"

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
    virtual void Unk06(void *a_pUnk);
    virtual void Unk08(void *a_pUnk);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TFLOAT m_fRadius; // 0x2E0
    TUINT8 m_aUnk2E4[0xC];
};

TDEFINE_CLASS(AProjectileSavageCabbageOoze, AGenericProjectile, 0x10000, 16);

AProjectileSavageCabbageOoze::AProjectileSavageCabbageOoze()
    : AGenericProjectile(22, new TUnk7F15C758(this, 0.279f, -0x93, 0))
{
    m_fRadius = 2.0f;
}

AProjectileSavageCabbageOoze::~AProjectileSavageCabbageOoze() {}

void AProjectileSavageCabbageOoze::Unk06(void *a_pUnk)
{
    Unk05(1);
    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(m_vUnk20, m_fRadius, &uiCount, TNULL, 1, 500, 0, 1);
    AEntityIOPacket oPacket(6, TNULL);
    for (TUINT32 i = 0; i < uiCount; i++) {
        TUnk7F1636E4 oHit(0, &m_vUnk20, ((TUnk7F15A74COwner *)m_pUnk08)->m_iDamage, ((TUnk7F15A74COwner *)m_pUnk08)->m_iRecoil, TVector4::VEC_ZERO, 0);
        oPacket.m_pUnk4 = &oHit;
        pResults[i].m_pEntity->HandleEntityIO((ABaseEntity *)m_pUnk08, (const AEntityIOPacket &)oPacket);
    }
}

void AProjectileSavageCabbageOoze::Unk08(void *a_pUnk)
{
    Unk05(1);
    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(m_vUnk20, m_fRadius, &uiCount, TNULL, 1, 500, 0, 1);
    AEntityIOPacket oPacket(6, TNULL);
    for (TUINT32 i = 0; i < uiCount; i++) {
        TUnk7F1636E4 oHit(0, &m_vUnk20, ((TUnk7F15A74COwner *)m_pUnk08)->m_iDamage, ((TUnk7F15A74COwner *)m_pUnk08)->m_iRecoil, TVector4::VEC_ZERO, 0);
        oPacket.m_pUnk4 = &oHit;
        pResults[i].m_pEntity->HandleEntityIO((ABaseEntity *)m_pUnk08, (const AEntityIOPacket &)oPacket);
    }
}

TFLOAT AProjectileSavageCabbageOoze::UnkStripped() { return -1.0f; }
