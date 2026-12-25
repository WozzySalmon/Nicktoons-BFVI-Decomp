// Unit 0x7F158A78-0x7F15909C: AModelProjectile, a projectile with a model.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABaseEntity.h"
#include "game/AModelInstance.h"
#include "game/ACollisionObject.h"
#include "game/AModelProjectile.h"
#include "toshi/TMatrix44.h"
#include "toshi/TModelAnimInterface.h"
#include "game/AModelFactory.h"


TMatrix44 g_mModelProjectileTurnX(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 g_mModelProjectileTurnY(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 g_mModelProjectileTurnXBack(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 g_mModelProjectileTurnXY(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);

AModelProjectile::AModelProjectile(TINT a_iType, const TCHAR *a_szModel)
    : AGenericProjectile(a_iType, new AProjectileSphereCollision(this, 0.279f, -0x93, 0)), m_pModel(TNULL), m_iSequence(0)
{
    if (a_szModel) {
        m_pModel = AModelFactory::ms_pSingleton->CreateInstance(a_szModel, 1);
        m_pModel->SetVisible(TFALSE);
        m_iSequence = m_pModel->m_pAnimInterface->GetAnimID("anim_loop");
    }
}

AModelProjectile::~AModelProjectile()
{
    if (m_pModel) {
        AModelFactory::ms_pSingleton->DestroyInstance(m_pModel);
        m_pModel = TNULL;
    }
}

void AModelProjectile::Activate(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
    if (m_pModel) {
        m_pModel->SetVisible(TTRUE);
        m_pModel->m_pAnimInterface->AddAnim(m_iSequence, 0.0f, 1.0f, 1.0f);
        m_pModel->Update(0.1f);
    }
    UpdateModel();
}

void AModelProjectile::Stop()
{
    if (m_pModel) {
        m_pModel->m_pAnimInterface->StopAllAnims(0.0f);
        m_pModel->SetVisible(TFALSE);
    }
    AGenericProjectile::Deactivate(TTRUE);
}

void AModelProjectile::SetModelVisible(TBOOL a_bVisible)
{
    if (m_pModel)
        m_pModel->SetVisible(a_bVisible);
}

void AModelProjectile::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
    UpdateModel();
}

void AModelProjectile::UpdateModel()
{
    TMatrix44 oTransform;
    GetMatrix(oTransform);
    if (m_pModel)
        m_pModel->SetMatrix(oTransform * g_mModelProjectileTurnXY);
}

void AModelProjectile::OnHitWorld(AProjectileHit *a_pHit)
{
    DamageAround(a_pHit->m_vPosition);
    Stop();
}

void AModelProjectile::OnHitPlayer(AProjectileHit *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Stop();
}

void AModelProjectile::OnHitEntity(AProjectileHit *a_pHit)
{
    ABaseEntity *pEntity = a_pHit->m_pEntity;
    if (pEntity && pEntity->GetCollisionObject() && (pEntity->GetCollisionObject()->m_iGroups & m_pOwner->GetCollisionMask()))
        Stop();
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AModelProjectile_Stripped()
{
    return -1.0f;
}
