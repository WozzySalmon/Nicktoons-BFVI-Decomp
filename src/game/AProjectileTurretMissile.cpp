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

TAnimation *TModelAnimInterface_AddAnim(TModelAnimInterface *a_pAnim, TINT16 a_iSequence, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fBlendOut) __asm__("AddAnim__19TModelAnimInterfacesfff");

void TModelAnimInterface_StopAllAnims(TModelAnimInterface *a_pAnim, TFLOAT a_fTime) __asm__("StopAllAnims__19TModelAnimInterfacef");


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

AProjectileTurretMissile::AProjectileTurretMissile(TINT a_iType, const TCHAR *a_szName, TFLOAT a_fRadius)
    : AGenericProjectile(a_iType, new AProjectileSphereCollision(this, a_fRadius, -0x93, 0)),
      m_pModelInstance(TNULL),
      m_iSequence(-1)
{
    if (a_szName != TNULL)
    {
        m_pModelInstance = AModelFactory::ms_pSingleton->CreateInstance(a_szName, 1);
        m_pModelInstance->m_uiFlags &= ~1;
    }
}

AProjectileTurretMissile::~AProjectileTurretMissile()
{
    if (m_pModelInstance != TNULL)
        AModelFactory::ms_pSingleton->DestroyInstance(m_pModelInstance);
}

void AProjectileTurretMissile::Activate(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
    if (m_pModelInstance != TNULL) {
        m_pModelInstance->m_uiFlags |= 1;
        if (m_iSequence != -1)
            TModelAnimInterface_AddAnim(m_pModelInstance->m_pAnimInterface, m_iSequence, 0.0f, 1.0f, 1.0f);
        m_pModelInstance->Update(0.1f);
        UpdateModel();
    }
    m_fLifeTime = 10.5f;
}

void AProjectileTurretMissile::Disappear()
{
    if (m_pModelInstance != TNULL)
    {
        if (m_iSequence != -1)
            TModelAnimInterface_StopAllAnims(m_pModelInstance->m_pAnimInterface, 0.0f);
        m_pModelInstance->m_uiFlags &= ~1;
    }
    AGenericProjectile::Deactivate(1);
}

void AProjectileTurretMissile::Tick(TFLOAT a_fDeltaTime)
{
    m_fLifeTime -= a_fDeltaTime;
    if (m_fLifeTime < 0.0f)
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
    if (m_pModelInstance != TNULL) {
        TMatrix44 oMatrix;
        GetMatrix(oMatrix);
        static TMatrix44 s_oTurn(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        m_pModelInstance->SetMatrix(oMatrix * s_oTurn);
    }
}

void AProjectileTurretMissile::OnHitWorld(AProjectileHit *a_pHit)
{
    Disappear();
}

void AProjectileTurretMissile::OnHitPlayer(AProjectileHit *a_pHit)
{
    HitEntity(a_pHit);
    Disappear();
}

void AProjectileTurretMissile::OnHitEnemy(AProjectileHit *a_pHit)
{
    HitEntity(a_pHit);
    Disappear();
}

void AProjectileTurretMissile::OnHitEntity(AProjectileHit *a_pHit)
{
    HitEntity(a_pHit);
    Disappear();
}

TFLOAT AProjectileTurretMissile::UnkStripped() { return -1.0f; }
