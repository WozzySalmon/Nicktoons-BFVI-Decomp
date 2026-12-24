#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "game/AGenericProjectile.h"
#include "game/AModelInstance.h"
#include "game/AProjectileTurretMissile.h"
#include "game/AModelFactory.h"

class AModelInstance;


class TAnimation;

class TModelAnimInterface;

TAnimation *fn_7F028614(TModelAnimInterface *a_pAnim, TINT16 a_iSequence, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fBlendOut) __asm__("AddAnim__19TModelAnimInterfacesfff");

void fn_7F02885C(TModelAnimInterface *a_pAnim, TFLOAT a_fTime) __asm__("StopAllAnims__19TModelAnimInterfacef");


TClass *AProjectileTurretMissile::GetClass() const { return &ms_oClass; }

TObject *AProjectileTurretMissile::CreateTObject()
{
    return new AProjectileTurretMissile(0xD, "fishfood.trb", 0.15f);
}

TObject *AProjectileTurretMissile::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) AProjectileTurretMissile(0xD, "fishfood.trb", 0.15f);
}

void AProjectileTurretMissile::InitialiseClass() {}

void AProjectileTurretMissile::DeinitialiseClass() {}

TClass AProjectileTurretMissile::ms_oClass("AProjectileTurretMissile", &AGenericProjectile::ms_oClass, AProjectileTurretMissile::CreateTObject, AProjectileTurretMissile::CreateTObjectInPlace,
                       AProjectileTurretMissile::InitialiseClass, AProjectileTurretMissile::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileTurretMissile), 16);

AProjectileTurretMissile::AProjectileTurretMissile(TINT a_iUnk, const TCHAR *a_szName, TFLOAT a_fUnk)
    : AGenericProjectile(a_iUnk, new TUnk7F15C758(this, a_fUnk, -0x93, 0)),
      m_pUnk2E0(TNULL),
      m_iUnk2E4(-1)
{
    if (a_szName != TNULL)
    {
        m_pUnk2E0 = AModelFactory::ms_pSingleton->CreateInstance(a_szName, 1);
        m_pUnk2E0->m_uiUnk5C &= ~1;
    }
}

AProjectileTurretMissile::~AProjectileTurretMissile()
{
    if (m_pUnk2E0 != TNULL)
        AModelFactory::ms_pSingleton->DestroyInstance(m_pUnk2E0);
}

void AProjectileTurretMissile::Activate(ABaseEntity *a_pUnk)
{
    AGenericProjectile::Activate(a_pUnk);
    if (m_pUnk2E0 != TNULL) {
        m_pUnk2E0->m_uiUnk5C |= 1;
        if (m_iUnk2E4 != -1)
            fn_7F028614(m_pUnk2E0->m_pUnk48, m_iUnk2E4, 0.0f, 1.0f, 1.0f);
        m_pUnk2E0->Update(0.1f);
        UpdateModel();
    }
    m_fUnk2E8 = 10.5f;
}

void AProjectileTurretMissile::Disappear()
{
    if (m_pUnk2E0 != TNULL)
    {
        if (m_iUnk2E4 != -1)
            fn_7F02885C(m_pUnk2E0->m_pUnk48, 0.0f);
        m_pUnk2E0->m_uiUnk5C &= ~1;
    }
    AGenericProjectile::Deactivate(1);
}

void AProjectileTurretMissile::Tick(TFLOAT a_fDeltaTime)
{
    m_fUnk2E8 -= a_fDeltaTime;
    if (m_fUnk2E8 < 0.0f)
        Disappear();
    else
    {
        AGenericProjectile::Tick(a_fDeltaTime);
        UpdateModel();
    }
}

// Turns the model to where the missile flies.
void AProjectileTurretMissile::UpdateModel()
{
    if (m_pUnk2E0 != TNULL) {
        TMatrix44 oMatrix;
        GetMatrix(oMatrix);
        static TMatrix44 s_oTurn(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        m_pUnk2E0->SetMatrix(oMatrix * s_oTurn);
    }
}

void AProjectileTurretMissile::OnHitWorld(TUnk7F15C448Result *a_pUnk)
{
    Disappear();
}

void AProjectileTurretMissile::OnHitPlayer(TUnk7F15C448Result *a_pUnk)
{
    HitEntity(a_pUnk);
    Disappear();
}

void AProjectileTurretMissile::OnHitEnemy(TUnk7F15C448Result *a_pUnk)
{
    HitEntity(a_pUnk);
    Disappear();
}

void AProjectileTurretMissile::OnHitEntity(TUnk7F15C448Result *a_pUnk)
{
    HitEntity(a_pUnk);
    Disappear();
}

TFLOAT AProjectileTurretMissile::UnkStripped() { return -1.0f; }
