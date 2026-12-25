// Unit 0x7F0F758C-0x7F0F8280: ASavageCabbageLeaves, the leaves around the
// savage cabbage (a boss).
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AModel.h"
#include "game/AModelInstance.h"
#include "game/AEntityModelComponent.h"
#include "game/ASavageCabbage.h"
#include "game/ASavageCabbageLeaves.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACollisionObject.h"
#include "game/AEntityFlags.h"
#include "toshi/TMemory.h"
#include "toshi/TModelAnimInterface.h"
#include "game/ACollisionMasks.h"

TDEFINE_CLASS_NORUNTIME(ASavageCabbageLeaves, ABaseEntity, 0x10000, 1);

ASavageCabbageLeaves::ASavageCabbageLeaves(ASavageCabbage *a_pOwner)
    : m_pOwner(a_pOwner), m_iRing(-1), m_pModel(TNULL), m_pCollision(TNULL), m_oFX(a_pOwner)
{
    TVector4 vHalfSize(15.0f, 7.5f, 15.0f, 1.0f);
    SetBBox(vHalfSize);
    SetVisible(TTRUE);
}

ASavageCabbageLeaves::~ASavageCabbageLeaves()
{
    delete m_pModel;
    if (m_pCollision) {
        delete m_pCollision->m_pModelInstance;
        delete m_pCollision;
    }
}

void ASavageCabbageLeaves::CreateRing(TINT a_iRing)
{
    m_iRing = a_iRing;
    ABaseEntity::Create();
    switch (a_iRing) {
        case 0: {
            m_pModel = new AEntityModelComponent(this, "InnerLeaves.trb");
            m_oFX.Initialize("InnerLeaves.trb", m_pModel);
            TModelAnimInterface *pAnim = m_pModel->m_pModelInstance->m_pAnimInterface;
            m_aiAnimations[STATE_Closed] = pAnim->GetAnimID("closed_inl");
            m_aiAnimations[STATE_Closing] = pAnim->GetAnimID("closing_inl");
            m_aiAnimations[STATE_Open30] = pAnim->GetAnimID("open30_inl");
            m_aiAnimations[STATE_Open60] = pAnim->GetAnimID("open60_inl");
            m_aiAnimations[STATE_Open100] = pAnim->GetAnimID("open100_inl");
            m_aiAnimations[STATE_Open30Loop] = pAnim->GetAnimID("open30loop_inl");
            m_aiAnimations[STATE_Open60Loop] = pAnim->GetAnimID("open60loop_inl");
            m_aiAnimations[STATE_Open100Loop] = pAnim->GetAnimID("open100loop_inl");
            m_aiAnimations[STATE_Shake] = pAnim->GetAnimID("shake_inl");
            m_aiAnimations[STATE_Munch] = pAnim->GetAnimID("munch_inl");
            break;
        }
        case 1: {
            m_pModel = new AEntityModelComponent(this, "MiddleLeaves.trb");
            m_oFX.Initialize("MiddleLeaves.trb", m_pModel);
            TModelAnimInterface *pAnim = m_pModel->m_pModelInstance->m_pAnimInterface;
            m_aiAnimations[STATE_Closed] = pAnim->GetAnimID("closed_mdl");
            m_aiAnimations[STATE_Closing] = pAnim->GetAnimID("closing_mdl");
            m_aiAnimations[STATE_Open30] = pAnim->GetAnimID("open30_mdl");
            m_aiAnimations[STATE_Open60] = pAnim->GetAnimID("open60_mdl");
            m_aiAnimations[STATE_Open100] = pAnim->GetAnimID("open100_mdl");
            m_aiAnimations[STATE_Open30Loop] = pAnim->GetAnimID("open30loop_mdl");
            m_aiAnimations[STATE_Open60Loop] = pAnim->GetAnimID("open60loop_mdl");
            m_aiAnimations[STATE_Open100Loop] = pAnim->GetAnimID("open100loop_mdl");
            m_aiAnimations[STATE_Shake] = pAnim->GetAnimID("shake_mdl");
            m_aiAnimations[STATE_Munch] = pAnim->GetAnimID("munch_mdl");
            break;
        }
        case 2: {
            m_pModel = new AEntityModelComponent(this, "OuterLeaves.trb");
            m_oFX.Initialize("OuterLeaves.trb", m_pModel);
            TModelAnimInterface *pAnim = m_pModel->m_pModelInstance->m_pAnimInterface;
            m_aiAnimations[STATE_Closed] = pAnim->GetAnimID("closed_otl");
            m_aiAnimations[STATE_Closing] = pAnim->GetAnimID("closing_otl");
            m_aiAnimations[STATE_Open30] = pAnim->GetAnimID("open30_otl");
            m_aiAnimations[STATE_Open60] = pAnim->GetAnimID("open60_otl");
            m_aiAnimations[STATE_Open100] = pAnim->GetAnimID("open100_otl");
            m_aiAnimations[STATE_Open30Loop] = pAnim->GetAnimID("open30loop_otl");
            m_aiAnimations[STATE_Open60Loop] = pAnim->GetAnimID("open60loop_otl");
            m_aiAnimations[STATE_Open100Loop] = pAnim->GetAnimID("open100loop_otl");
            m_aiAnimations[STATE_Shake] = pAnim->GetAnimID("shake_otl");
            m_aiAnimations[STATE_Munch] = pAnim->GetAnimID("munch_otl");
            break;
        }
    }
    if (m_pCollision == TNULL) {
        m_pCollision = new ACollisionObject(this, 1, -1);
        ACollisionModelSet *pMeshes = m_pModel->m_pModelInstance->m_pModel->m_pCollision;
        ACollisionModelInstance *pInstance = new ACollisionModelInstance();
        pInstance->Create(pMeshes, m_pModel->m_pModelInstance->m_pSceneObject);
        m_pCollision->m_pModelInstance = pInstance;
        m_pCollision->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
        m_pCollision->m_iGroups = 0;
    }
    m_iCollisionMask = CollisionMask_Props;
    SetState(STATE_Closed);
}

void ASavageCabbageLeaves::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::SetMatrix(a_rcMatrix);
    m_pModel->SetTransform(a_rcMatrix);
}

void ASavageCabbageLeaves::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    m_pModel->m_pModelInstance->SetPosition(a_rcPosition);
}

void ASavageCabbageLeaves::Tick(TFLOAT a_fDeltaTime)
{
    m_pModel->Tick(a_fDeltaTime);
    UpdateState(a_fDeltaTime);
    m_oFX.Tick(a_fDeltaTime);
    ABaseEntity::Tick(a_fDeltaTime);
}

void ASavageCabbageLeaves::SetBBox(TVector4 a_vHalfSize)
{
    ABaseEntity::SetBBox(a_vHalfSize);
    m_fEntityRadius = a_vHalfSize.Magnitude();
}

void ASavageCabbageLeaves::SetVisible(TBOOL a_bVisible)
{
    ABaseEntity::SetVisible(a_bVisible);
    if (m_pModel)
        m_pModel->m_pModelInstance->SetVisible(a_bVisible);
    m_oFX.SetVisible(a_bVisible);
}

void ASavageCabbageLeaves::PreRenderUpdate()
{
    if (IsFlagged(AEntityFlags::FLAG_Moved))
        m_pModel->SetTransform(m_oMatrix);
    if ((GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High) {
        m_pModel->m_pModelInstance->SetVisible(TFALSE);
    } else {
        AModelInstance *pInstance = m_pModel->m_pModelInstance;
        pInstance->SetVisible(IsFlagged(AEntityFlags::FLAG_Visible));
    }
}

void ASavageCabbageLeaves::OpenMore()
{
    switch (m_iEntityState) {
        case STATE_Closed:
            SetState(STATE_Open30);
            break;
        case STATE_Open30:
        case STATE_Open30Loop:
            SetState(STATE_Open60);
            break;
        case STATE_Open60:
        case STATE_Open60Loop:
            SetState(STATE_Open100);
            break;
    }
}

void ASavageCabbageLeaves::Close()
{
    if (m_iEntityState != STATE_Closed)
        SetState(STATE_Closing);
}

void ASavageCabbageLeaves::Shake()
{
    SetState(STATE_Shake);
}

void ASavageCabbageLeaves::StopShaking()
{
    if (m_iEntityState == STATE_Shake)
        SetState(STATE_Open100Loop);
}

void ASavageCabbageLeaves::Munch()
{
    SetState(STATE_Munch);
}

void ASavageCabbageLeaves::StopMunching()
{
    SetState(STATE_Closed);
}

void ASavageCabbageLeaves::OnEnterState(TINT a_iState)
{
    TModelAnimInterface *pAnim = m_pModel->m_pModelInstance->m_pAnimInterface;
    TFLOAT fBlend = 0.1f;
    pAnim->StopAllAnims(fBlend);
    pAnim->AddAnim(m_aiAnimations[a_iState], fBlend, 1.0f, 1.0f);
    switch (a_iState) {
        case STATE_Open30:
        case STATE_Open30Loop:
        case STATE_Open60:
        case STATE_Open60Loop:
        case STATE_Closing:
        case STATE_Closed:
        case STATE_Munch:
            m_pCollision->m_iGroups = 0;
            break;
        case STATE_Open100:
        case STATE_Open100Loop:
        case STATE_Shake:
            m_pCollision->m_iGroups = CollisionMask_Solid;
            break;
    }
}

void ASavageCabbageLeaves::OnLeaveState(TINT a_iState)
{
}

void ASavageCabbageLeaves::UpdateState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
        case STATE_Open30:
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pAnimInterface->GetAnimationLength(m_aiAnimations[STATE_Open30]))
                SetState(STATE_Open30Loop);
            break;
        case STATE_Open60:
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pAnimInterface->GetAnimationLength(m_aiAnimations[STATE_Open60]))
                SetState(STATE_Open60Loop);
            break;
        case STATE_Open100:
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pAnimInterface->GetAnimationLength(m_aiAnimations[STATE_Open100]))
                SetState(STATE_Open100Loop);
            break;
        case STATE_Closing:
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pAnimInterface->GetAnimationLength(m_aiAnimations[STATE_Closing]))
                SetState(STATE_Closed);
            break;
        case STATE_Open30Loop:
        case STATE_Open60Loop:
        case STATE_Open100Loop:
        case STATE_Closed:
        case STATE_Shake:
            break;
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASavageCabbageLeaves_Stripped()
{
    return -1.0f;
}
