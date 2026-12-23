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
#include "game/TUnk7F15C758.h"

// What a projectile hit.
struct TUnk7F156850Hit {
    TObject *m_pObject;
};

class AProjectileCoconutNuke : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileCoconutNuke();
    virtual ~AProjectileCoconutNuke();
    virtual void Unk05(TINT a_iUnk);
    virtual void Unk04(TFLOAT a_fDeltaTime);
    virtual void Unk06(void *a_pUnk);
    virtual void Unk07(void *a_pHit);
    virtual void Unk08(void *a_pHit);
    virtual void Unk09(void *a_pHit);

    void Fire(TObject *a_pOwner, TFLOAT a_fRadius);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    AModelInstance *m_pModel; // 0x2E0
    TUINT8 m_aUnk2E4[0xC];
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

void AProjectileCoconutNuke::Fire(TObject *a_pOwner, TFLOAT a_fRadius)
{
    m_iUnk54 = 0;
    m_iUnk58 = 4;
    m_iUnk5C = 5;
    m_uiUnk64 |= 0xC;
    AGenericProjectile::Unk03(a_pOwner);
    ((TUnk7F15C758 *)m_pUnk50)->m_fUnk10 = a_fRadius;
    m_pModel->m_uiUnk5C |= 1;
    m_pModel->Update(0.1f);
    m_pModel->Unk7F0268FC(m_vUnk20);
}

void AProjectileCoconutNuke::Unk05(TINT a_iUnk)
{
    m_pModel->m_uiUnk5C &= ~1;
    AGenericProjectile::Unk05(a_iUnk);
}

void AProjectileCoconutNuke::Unk04(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Unk04(a_fDeltaTime);
    m_pModel->Unk7F0268FC(m_vUnk20);
}

void AProjectileCoconutNuke::Unk06(void *a_pUnk)
{
    Unk05(1);
}

void AProjectileCoconutNuke::Unk07(void *a_pHit)
{
    AGenericProjectile::Unk7F15D494(a_pHit);
    Unk05(1);
}

void AProjectileCoconutNuke::Unk08(void *a_pHit)
{
    if (((TUnk7F156850Hit *)a_pHit)->m_pObject != GetUnk08()) {
        m_iUnk58 = 0;
        AGenericProjectile::Unk7F15D494(a_pHit);
        Unk05(1);
    }
}

void AProjectileCoconutNuke::Unk09(void *a_pHit)
{
    if (!((TUnk7F156850Hit *)a_pHit)->m_pObject->IsA(&APropCatapult::ms_oClass)) {
        AGenericProjectile::Unk7F15D494(a_pHit);
        Unk05(1);
    }
}

TFLOAT AProjectileCoconutNuke::UnkStripped() { return -1.0f; }
