// Unit 0x7F158A78-0x7F15909C: TUnk7F158A78, a projectile with a model.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABaseEntity.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F158A78.h"
#include "toshi/TMatrix44.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TModelManager.h"

extern TModelManager *lbl_80135124 __asm__("lbl_80135124");

TMatrix44 lbl_800CF530(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 lbl_800CF570(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 lbl_800CF5B0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 lbl_800CF5F0(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);

TUnk7F158A78::TUnk7F158A78(TINT a_iType, const TCHAR *a_szModel)
    : AGenericProjectile(a_iType, new TUnk7F15C758(this, 0.279f, -0x93, 0)), m_pModel(TNULL), m_iSequence(0)
{
    if (a_szModel) {
        m_pModel = lbl_80135124->CreateModelInstance(a_szModel, 1);
        m_pModel->SetVisible(TFALSE);
        m_iSequence = m_pModel->m_pUnk48->Unk7F028700("anim_loop");
    }
}

TUnk7F158A78::~TUnk7F158A78()
{
    if (m_pModel) {
        lbl_80135124->DestroyModelInstance(m_pModel);
        m_pModel = TNULL;
    }
}

void TUnk7F158A78::Activate(ABaseEntity *a_pOwner)
{
    AGenericProjectile::Activate(a_pOwner);
    if (m_pModel) {
        m_pModel->SetVisible(TTRUE);
        m_pModel->m_pUnk48->Unk7F028614(m_iSequence, 0.0f, 1.0f, 1.0f);
        m_pModel->Update(0.1f);
    }
    UpdateModel();
}

void TUnk7F158A78::Stop()
{
    if (m_pModel) {
        m_pModel->m_pUnk48->Unk7F02885C(0.0f);
        m_pModel->SetVisible(TFALSE);
    }
    AGenericProjectile::Deactivate(TTRUE);
}

void TUnk7F158A78::SetModelVisible(TBOOL a_bVisible)
{
    if (m_pModel)
        m_pModel->SetVisible(a_bVisible);
}

void TUnk7F158A78::Tick(TFLOAT a_fDeltaTime)
{
    AGenericProjectile::Tick(a_fDeltaTime);
    UpdateModel();
}

void TUnk7F158A78::UpdateModel()
{
    TMatrix44 oTransform;
    GetMatrix(oTransform);
    if (m_pModel)
        m_pModel->SetMatrix(oTransform * lbl_800CF5F0);
}

void TUnk7F158A78::OnHitWorld(TUnk7F15C448Result *a_pHit)
{
    DamageAround(a_pHit->m_vPosition);
    Stop();
}

void TUnk7F158A78::OnHitPlayer(TUnk7F15C448Result *a_pHit)
{
    AGenericProjectile::HitEntity(a_pHit);
    Stop();
}

void TUnk7F158A78::OnHitEntity(TUnk7F15C448Result *a_pHit)
{
    ABaseEntity *pEntity = a_pHit->m_pEntity;
    if (pEntity && pEntity->GetCollisionObject() && (pEntity->GetCollisionObject()->m_iUnk8C & m_pOwner->GetCollisionMask()))
        Stop();
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT TUnk7F158A78_Stripped()
{
    return -1.0f;
}
