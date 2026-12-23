// Unit 0x7F156850-0x7F156D28: AProjectileCoconutNuke, a coconut fired by a
// catapult.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMatrix44.h"
#include "toshi/TModelManager.h"
#include "toshi/TObject.h"
#include "game/AGenericProjectile.h"
#include "game/AModelInstance.h"
#include "game/APropCatapult.h"

class AProjectileCoconutNuke : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileCoconutNuke();
    virtual ~AProjectileCoconutNuke();
    virtual void Deactivate(TBOOL a_bExplode);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEnemy(TUnk7F15C448Result *a_pHit);
    virtual void OnHitPlayer(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEntity(TUnk7F15C448Result *a_pHit);

    void Fire(ABaseEntity *a_pOwner, TFLOAT a_fRadius);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    AModelInstance *m_pModel; // 0x2E0
};

extern TModelManager *lbl_80135124 __asm__("lbl_80135124");

TDEFINE_CLASS(AProjectileCoconutNuke, AGenericProjectile, 0x10000, 16);

AProjectileCoconutNuke::AProjectileCoconutNuke()
    : AGenericProjectile(1, new TUnk7F15C758(this, 0.0f, 320, 0)), m_pModel(TNULL)
{
    m_pModel = lbl_80135124->CreateModelInstance("ALL_coconuke.trb", 1);
    m_pModel->SetMatrix(TMatrix44::IDENTITY);
    m_pModel->m_uiUnk5C &= ~1;
}

AProjectileCoconutNuke::~AProjectileCoconutNuke()
{
    lbl_80135124->DestroyModelInstance(m_pModel);
    m_pModel = TNULL;
}

void AProjectileCoconutNuke::Fire(ABaseEntity *a_pOwner, TFLOAT a_fRadius)
{
    m_iAttackType = 0;
    m_iDamage = 4;
    m_iRecoil = 5;
    m_uiProjectileFlags |= 0xC;
    AGenericProjectile::Activate(a_pOwner);
    ((TUnk7F15C758 *)m_pCollision)->m_fRadius = a_fRadius;
    m_pModel->m_uiUnk5C |= 1;
    m_pModel->Update(0.1f);
    m_pModel->Unk7F0268FC(m_vPosition);
}

void AProjectileCoconutNuke::Deactivate(TBOOL a_bExplode)
{
    m_pModel->m_uiUnk5C &= ~1;
    AGenericProjectile::Deactivate(a_bExplode);
}

void AProjectileCoconutNuke::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
    m_pModel->Unk7F0268FC(m_vPosition);
}

void AProjectileCoconutNuke::OnHitWorld(TUnk7F15C448Result *a_pHit)
{
    Deactivate(TTRUE);
}

void AProjectileCoconutNuke::OnHitEnemy(TUnk7F15C448Result *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Deactivate(TTRUE);
}

void AProjectileCoconutNuke::OnHitPlayer(TUnk7F15C448Result *a_pHit)
{
    if (a_pHit->m_pEntity != GetOwner()) {
        m_iDamage = 0;
        AGenericProjectile::HitEntity(a_pHit);
        Deactivate(TTRUE);
    }
}

void AProjectileCoconutNuke::OnHitEntity(TUnk7F15C448Result *a_pHit)
{
    if (!a_pHit->m_pEntity->IsA(&APropCatapult::ms_oClass)) {
        AGenericProjectile::HitEntity(a_pHit);
        Deactivate(TTRUE);
    }
}

TFLOAT AProjectileCoconutNuke::UnkStripped() { return -1.0f; }
