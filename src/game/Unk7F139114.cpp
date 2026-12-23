// Unit 0x7F139114-0x7F139580: APropRipZipper, a catapult that fires zippers.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TModelInstance.h"
#include "toshi/TSkeleton.h"
#include "game/AProjectileRipZipper.h"
#include "game/APropCatapult.h"
#include "game/TUnk7F069E78.h"

class APropRipZipper : public APropCatapult {
    TDECLARE_CLASS();

public:
    APropRipZipper();
    virtual ~APropRipZipper();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual TFLOAT Unk7F11E84C() { return CatapultData(this)->m_fHorizontalRange; }
    virtual TFLOAT Unk7F11E85C() { return CatapultData(this)->m_fHorizontalSpeed; }
    virtual TFLOAT Unk7F11E86C() { return CatapultData(this)->m_fVerticalSpeed; }
    virtual TFLOAT Unk7F11E87C() { return CatapultData(this)->m_fVerticalRangeMin; }
    virtual TFLOAT Unk7F11E88C() { return CatapultData(this)->m_fVerticalRangeMax; }
    virtual TFLOAT Unk7F11E89C() { return CatapultData(this)->m_fFireSpeed; }
    virtual TFLOAT Unk7F11E8AC() { return CatapultData(this)->m_fGravity; }
    virtual TFLOAT Unk7F11E8BC() { return CatapultData(this)->m_fCollisionRadius; }
    virtual TFLOAT Unk7F11E8CC() { return CatapultData(this)->m_fReloadSpeed; }
    virtual const TCHAR *Unk7F11E8DC() { return "A03_RZAmmo.trb"; }
    virtual void Fire();
    virtual void Unk7F11D1F4();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TFLOAT m_fProjectileTimer; // 0x370
    TUINT8 m_aUnk374[0xC];
};

class TUnk7F15EB28 {
public:
    TObject *Unk7F15EAFC(TINT a_iType) __asm__("fn_7F15EAFC");
    void Unk7F15E074(TINT a_iType, TINT a_iCount) __asm__("fn_7F15E074");
};

extern TUnk7F15EB28 *lbl_80135630 __asm__("lbl_80135630");

TDEFINE_CLASS(APropRipZipper, APropCatapult, 0x10000, 16);

APropRipZipper::APropRipZipper()
    : m_fProjectileTimer(20.0f)
{
}

APropRipZipper::~APropRipZipper() {}

void APropRipZipper::Unk7F11D1F4()
{
    lbl_80135630->Unk7F15E074(23, 16);
}

void APropRipZipper::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    APropCatapult::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C8E44(&m_fProjectileTimer, "ProjectileTimer");
}

void APropRipZipper::Fire()
{
    TVector4 vVelocity = m_oTransform.AsBasisVector4(BASISVECTOR_FORWARD) * m_fFireSpeed;
    vVelocity.w = 1.0f;
    AProjectileRipZipper *pProjectile = (AProjectileRipZipper *)lbl_80135630->Unk7F15EAFC(23);
    if (pProjectile != TNULL) {
        TMatrix44 oMatrix;
        Unk7F0CC3F0()->m_pAnimation->GetBoneMatrix(m_iCoconukeNode, &oMatrix);
        pProjectile->m_vUnk20 = oMatrix.GetTranslation();
        pProjectile->m_uiUnk64 &= ~1;
        pProjectile->Unk7F159668(this, m_fCollisionRadius);
        pProjectile->m_vUnk30 = vVelocity;
        pProjectile->SetUnk40(TVector4(0.0f, m_fGravity, 0.0f));
        pProjectile->m_uiUnk64 |= 3;
        pProjectile->Unk7F15D600();
        pProjectile->m_fUnk10 = m_fProjectileTimer;
    }
}

TFLOAT APropRipZipper::UnkStripped() { return -1.0f; }
