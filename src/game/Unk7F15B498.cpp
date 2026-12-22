#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "game/AGenericProjectile.h"
#include "game/AModelInstance.h"
#include "game/AProjectileTurretMissile.h"
#include "toshi/TModelManager.h"

class AModelInstance;
class TModelManager;
class TModelAnimInterface;

void fn_7F02885C(void *a_pUnk, TFLOAT a_fUnk) __asm__("fn_7F02885C");
void fn_7F15B7CC(void *a_pThis) __asm__("fn_7F15B7CC");
void fn_7F15D494(void *a_pThis, void *a_pUnk) __asm__("Unk7F15D494__18AGenericProjectileP18TUnk7F15C448Result");

class TUnk7F15C758 {
public:
    TUnk7F15C758(void *a_pOwner, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk) __asm__("fn_7F15C758");
    TUINT8 m_aUnk[0x14];
};

extern TModelManager *lbl_80135124;

TClass *AProjectileTurretMissile::GetClass() const { return &ms_oClass; }

void AProjectileTurretMissile::InitialiseClass() {}
void AProjectileTurretMissile::DeinitialiseClass() {}

TClass AProjectileTurretMissile::ms_oClass("AProjectileTurretMissile", &AGenericProjectile::ms_oClass, AProjectileTurretMissile::CreateTObject, AProjectileTurretMissile::CreateTObjectInPlace,
                       AProjectileTurretMissile::InitialiseClass, AProjectileTurretMissile::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileTurretMissile), 16);

TObject *AProjectileTurretMissile::CreateTObject()
{
    return new AProjectileTurretMissile(0xD, "fishfood.trb", 0.15f);
}

TObject *AProjectileTurretMissile::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) AProjectileTurretMissile(0xD, "fishfood.trb", 0.15f);
}

AProjectileTurretMissile::AProjectileTurretMissile(TINT a_iUnk, const TCHAR *a_szName, TFLOAT a_fUnk)
    : AGenericProjectile(a_iUnk, new TUnk7F15C758(this, -0x93, 0, a_fUnk)),
      m_pUnk2E0(TNULL),
      m_iUnk2E4(-1)
{
    if (a_szName != TNULL)
    {
        m_pUnk2E0 = lbl_80135124->CreateModelInstance(a_szName, 1);
        m_pUnk2E0->m_uiUnk5C &= ~1;
    }
}

AProjectileTurretMissile::~AProjectileTurretMissile()
{
    if (m_pUnk2E0 != TNULL)
        lbl_80135124->DestroyModelInstance(m_pUnk2E0);
}

void AProjectileTurretMissile::Unk11()
{
    if (m_pUnk2E0 != TNULL)
    {
        if (m_iUnk2E4 != -1)
            fn_7F02885C(m_pUnk2E0->m_pUnk48, 0.0f);
        m_pUnk2E0->m_uiUnk5C &= ~1;
    }
    AGenericProjectile::Unk05(1);
}

void AProjectileTurretMissile::Unk04(TFLOAT a_fDeltaTime)
{
    m_fUnk2E8 -= a_fDeltaTime;
    if (!(m_fUnk2E8 >= 0.0f))
        Unk11();
    else
    {
        AGenericProjectile::Unk04(a_fDeltaTime);
        fn_7F15B7CC(this);
    }
}

void AProjectileTurretMissile::Unk06()
{
    Unk11();
}

void AProjectileTurretMissile::Unk07(void *a_pUnk)
{
    Unk7F15D494(a_pUnk);
    Unk11();
}

void AProjectileTurretMissile::Unk08(void *a_pUnk)
{
    Unk7F15D494(a_pUnk);
    Unk11();
}

void AProjectileTurretMissile::Unk09(void *a_pUnk)
{
    Unk7F15D494(a_pUnk);
    Unk11();
}

TINT AProjectileTurretMissile::Unk10()
{
    return 6;
}
