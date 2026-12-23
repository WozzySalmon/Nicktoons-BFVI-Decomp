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
#include "game/TUnk7F081F48.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F0CFlags.h"
#include "toshi/TMemory.h"
#include "toshi/TModelAnimInterface.h"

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
        delete m_pCollision->m_pUnk84;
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
            TModelAnimInterface *pAnim = m_pModel->m_pModelInstance->m_pUnk48;
            m_aiAnimations[STATE_Closed] = pAnim->Unk7F028700("closed_inl");
            m_aiAnimations[STATE_Closing] = pAnim->Unk7F028700("closing_inl");
            m_aiAnimations[STATE_Open30] = pAnim->Unk7F028700("open30_inl");
            m_aiAnimations[STATE_Open60] = pAnim->Unk7F028700("open60_inl");
            m_aiAnimations[STATE_Open100] = pAnim->Unk7F028700("open100_inl");
            m_aiAnimations[STATE_Open30Loop] = pAnim->Unk7F028700("open30loop_inl");
            m_aiAnimations[STATE_Open60Loop] = pAnim->Unk7F028700("open60loop_inl");
            m_aiAnimations[STATE_Open100Loop] = pAnim->Unk7F028700("open100loop_inl");
            m_aiAnimations[STATE_Shake] = pAnim->Unk7F028700("shake_inl");
            m_aiAnimations[STATE_Munch] = pAnim->Unk7F028700("munch_inl");
            break;
        }
        case 1: {
            m_pModel = new AEntityModelComponent(this, "MiddleLeaves.trb");
            m_oFX.Initialize("MiddleLeaves.trb", m_pModel);
            TModelAnimInterface *pAnim = m_pModel->m_pModelInstance->m_pUnk48;
            m_aiAnimations[STATE_Closed] = pAnim->Unk7F028700("closed_mdl");
            m_aiAnimations[STATE_Closing] = pAnim->Unk7F028700("closing_mdl");
            m_aiAnimations[STATE_Open30] = pAnim->Unk7F028700("open30_mdl");
            m_aiAnimations[STATE_Open60] = pAnim->Unk7F028700("open60_mdl");
            m_aiAnimations[STATE_Open100] = pAnim->Unk7F028700("open100_mdl");
            m_aiAnimations[STATE_Open30Loop] = pAnim->Unk7F028700("open30loop_mdl");
            m_aiAnimations[STATE_Open60Loop] = pAnim->Unk7F028700("open60loop_mdl");
            m_aiAnimations[STATE_Open100Loop] = pAnim->Unk7F028700("open100loop_mdl");
            m_aiAnimations[STATE_Shake] = pAnim->Unk7F028700("shake_mdl");
            m_aiAnimations[STATE_Munch] = pAnim->Unk7F028700("munch_mdl");
            break;
        }
        case 2: {
            m_pModel = new AEntityModelComponent(this, "OuterLeaves.trb");
            m_oFX.Initialize("OuterLeaves.trb", m_pModel);
            TModelAnimInterface *pAnim = m_pModel->m_pModelInstance->m_pUnk48;
            m_aiAnimations[STATE_Closed] = pAnim->Unk7F028700("closed_otl");
            m_aiAnimations[STATE_Closing] = pAnim->Unk7F028700("closing_otl");
            m_aiAnimations[STATE_Open30] = pAnim->Unk7F028700("open30_otl");
            m_aiAnimations[STATE_Open60] = pAnim->Unk7F028700("open60_otl");
            m_aiAnimations[STATE_Open100] = pAnim->Unk7F028700("open100_otl");
            m_aiAnimations[STATE_Open30Loop] = pAnim->Unk7F028700("open30loop_otl");
            m_aiAnimations[STATE_Open60Loop] = pAnim->Unk7F028700("open60loop_otl");
            m_aiAnimations[STATE_Open100Loop] = pAnim->Unk7F028700("open100loop_otl");
            m_aiAnimations[STATE_Shake] = pAnim->Unk7F028700("shake_otl");
            m_aiAnimations[STATE_Munch] = pAnim->Unk7F028700("munch_otl");
            break;
        }
    }
    if (m_pCollision == TNULL) {
        m_pCollision = new TUnk7F082750(this, 1, -1);
        TUnk7F081788 *pMeshes = m_pModel->m_pModelInstance->m_pUnk44->m_pCollision;
        TUnk7F081F48 *pInstance = new TUnk7F081F48();
        pInstance->Init(pMeshes, m_pModel->m_pModelInstance->m_pUnk4C);
        m_pCollision->m_pUnk84 = pInstance;
        m_pCollision->m_uiFlags80 |= TUnk7F082750::FLAG_ORIENTED;
        m_pCollision->m_iUnk8C = 0;
    }
    m_iUnk60 = 0x200;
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
    m_pModel->m_pModelInstance->Unk7F0268FC(a_rcPosition);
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
    m_fUnk68 = a_vHalfSize.Magnitude();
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
    if (IsFlagged(0x8000))
        m_pModel->SetTransform(m_oMatrix);
    if ((GetFlags() & 0xE00) != 0x800) {
        m_pModel->m_pModelInstance->SetVisible(TFALSE);
    } else {
        AModelInstance *pInstance = m_pModel->m_pModelInstance;
        pInstance->SetVisible(IsFlagged(4));
    }
}

void ASavageCabbageLeaves::OpenMore()
{
    switch (m_iUnk0C) {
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
    if (m_iUnk0C != STATE_Closed)
        SetState(STATE_Closing);
}

void ASavageCabbageLeaves::Shake()
{
    SetState(STATE_Shake);
}

void ASavageCabbageLeaves::StopShaking()
{
    if (m_iUnk0C == STATE_Shake)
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
    TModelAnimInterface *pAnim = m_pModel->m_pModelInstance->m_pUnk48;
    TFLOAT fBlend = 0.1f;
    pAnim->Unk7F02885C(fBlend);
    pAnim->Unk7F028614(m_aiAnimations[a_iState], fBlend, 1.0f, 1.0f);
    switch (a_iState) {
        case STATE_Open30:
        case STATE_Open30Loop:
        case STATE_Open60:
        case STATE_Open60Loop:
        case STATE_Closing:
        case STATE_Closed:
        case STATE_Munch:
            m_pCollision->m_iUnk8C = 0;
            break;
        case STATE_Open100:
        case STATE_Open100Loop:
        case STATE_Shake:
            m_pCollision->m_iUnk8C = -0xB1;
            break;
    }
}

void ASavageCabbageLeaves::OnLeaveState(TINT a_iState)
{
}

void ASavageCabbageLeaves::UpdateState(TFLOAT a_fDeltaTime)
{
    switch (m_iUnk0C) {
        case STATE_Open30:
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pUnk48->Unk7F0288DC(m_aiAnimations[STATE_Open30]))
                SetState(STATE_Open30Loop);
            break;
        case STATE_Open60:
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pUnk48->Unk7F0288DC(m_aiAnimations[STATE_Open60]))
                SetState(STATE_Open60Loop);
            break;
        case STATE_Open100:
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pUnk48->Unk7F0288DC(m_aiAnimations[STATE_Open100]))
                SetState(STATE_Open100Loop);
            break;
        case STATE_Closing:
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pUnk48->Unk7F0288DC(m_aiAnimations[STATE_Closing]))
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

TUnk7F082750 *ASavageCabbageLeaves::GetCollisionObject()
{
    return m_pCollision;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASavageCabbageLeaves_Stripped()
{
    return -1.0f;
}
