// Unit 0x7F139114-0x7F139580: APropRipZipper, a catapult that fires zippers.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TSkeleton.h"
#include "game/AModelInstance.h"
#include "game/AProjectileRipZipper.h"
#include "game/APropCatapult.h"
#include "game/AEntityParams.h"
#include "game/AProjectileManager.h"

class APropRipZipper : public APropCatapult {
    TDECLARE_CLASS();

public:
    APropRipZipper();
    virtual ~APropRipZipper();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual TFLOAT GetHorizontalRange() { return CatapultData(this)->m_fHorizontalRange; }
    virtual TFLOAT GetHorizontalSpeed() { return CatapultData(this)->m_fHorizontalSpeed; }
    virtual TFLOAT GetVerticalSpeed() { return CatapultData(this)->m_fVerticalSpeed; }
    virtual TFLOAT GetVerticalRangeMin() { return CatapultData(this)->m_fVerticalRangeMin; }
    virtual TFLOAT GetVerticalRangeMax() { return CatapultData(this)->m_fVerticalRangeMax; }
    virtual TFLOAT GetFireSpeed() { return CatapultData(this)->m_fFireSpeed; }
    virtual TFLOAT GetGravity() { return CatapultData(this)->m_fGravity; }
    virtual TFLOAT GetCollisionRadius() { return CatapultData(this)->m_fCollisionRadius; }
    virtual TFLOAT GetReloadSpeed() { return CatapultData(this)->m_fReloadSpeed; }
    virtual const TCHAR *GetAmmoModel() { return "A03_RZAmmo.trb"; }
    virtual void Fire();
    virtual void InitAmmo();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TFLOAT m_fProjectileTimer; // 0x370
};

TDEFINE_CLASS(APropRipZipper, APropCatapult, 0x10000, 16);

APropRipZipper::APropRipZipper()
    : m_fProjectileTimer(20.0f)
{
}

APropRipZipper::~APropRipZipper() {}

void APropRipZipper::InitAmmo()
{
    AProjectileManager::GetSingleton()->InitPool(PROJECTILETYPE_RipZipper, 16);
}

void APropRipZipper::ProcessParams(AEntityParams *a_pProperties)
{
    APropCatapult::ProcessParams(a_pProperties);
    a_pProperties->GetValue(&m_fProjectileTimer, "ProjectileTimer");
}

void APropRipZipper::Fire()
{
    TVector4 vVelocity = m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * m_fFireSpeed;
    vVelocity.w = 1.0f;
    AProjectileRipZipper *pProjectile = (AProjectileRipZipper *)AProjectileManager::GetSingleton()->CreateProjectile(PROJECTILETYPE_RipZipper);
    if (pProjectile != TNULL) {
        TMatrix44 oMatrix;
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iCoconukeNode, &oMatrix);
        pProjectile->m_vPosition = oMatrix.GetTranslation();
        pProjectile->m_uiProjectileFlags &= ~1;
        pProjectile->ActivateWithRadius(this, m_fCollisionRadius);
        pProjectile->m_vVelocity = vVelocity;
        pProjectile->SetAcceleration(TVector4(0.0f, m_fGravity, 0.0f));
        pProjectile->m_uiProjectileFlags |= 3;
        pProjectile->StartParticleEffect();
        pProjectile->m_fLifetime = m_fProjectileTimer;
    }
}

TFLOAT APropRipZipper::UnkStripped() { return -1.0f; }
