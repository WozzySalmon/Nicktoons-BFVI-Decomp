// Unit 0x7F0CA934-0x7F0CB4CC: AProp, the base of the level's props.
#include <new>
#include "game/AModelInstance.h"
#include "game/AProp.h"
#include "game/AModel.h"
#include "game/AEntityParams.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACollisionObject.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TSkeleton.h"
#include "game/ACollisionMasks.h"

TDEFINE_CLASS_NORUNTIME(AProp, AVisibleEntity, 0x0, 1);

AProp::AProp()
    : m_iLastAnimation(-1), m_pCollisionObject(TNULL), m_iHasMesh(0)
{
}

AProp::~AProp()
{
    if (m_pCollisionObject) {
        delete m_pCollisionObject->m_pModelInstance;
        delete m_pCollisionObject;
    }
}

void AProp::Create()
{
    ABaseEntity::Create();
}

void AProp::ProcessParams(AEntityParams *a_pProperties)
{
    ABaseEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
    a_pProperties->GetString(&m_szMesh, "Mesh");
    CreateModelComponent();
    CreateFXBreakpointComponent();
    m_szMesh = TNULL;
    CreateCollisionObject();
}

void AProp::PostCreate()
{
    ATriggerUtil::PostCreate();
}

void AProp::SetMesh(const TCHAR *a_szMesh)
{
    if (m_iHasMesh == 0) {
        m_szMesh = a_szMesh;
        CreateModelComponent();
        m_szMesh = TNULL;
        CreateCollisionObject();
        m_iHasMesh = 1;
    }
}

void AProp::CreateCollisionObject()
{
    if (!GetCollisionObject()) {
        m_pCollisionObject = new ACollisionObject(this, 1, -1);
        ACollisionModelSet *pMeshes = GetModelComponent()->m_pModelInstance->m_pModel->m_pCollision;
        if (pMeshes) {
            ACollisionModelInstance *pInstance = new ACollisionModelInstance();
            pInstance->Create(pMeshes, GetModelComponent()->m_pModelInstance->m_pSceneObject);
            GetCollisionObject()->m_pModelInstance = pInstance;
        } else {
            GetCollisionObject()->SetHalfSize(m_oVec50);
        }
        m_pCollisionObject->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
    }
    m_iCollisionMask = CollisionMask_Props;
}

void AProp::SetBBox(TVector4 a_oHalfSize)
{
    ABaseEntity::SetBBox(a_oHalfSize);
    m_fEntityRadius = a_oHalfSize.Magnitude();
    m_pCollisionObject->SetHalfSize(a_oHalfSize);
    m_pCollisionObject->m_iGroups = CollisionMask_Solid;
}

void AProp::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    TVector4 vUp;
    vUp.Set(m_oMatrix.AsBasisVector3(BASISVECTOR_UP) * GetCollisionObject()->m_vHalfSize.y);
    m_pCollisionObject->SetCenter(a_rcPosition - vUp);
}

TVector4 AProp::GetBasePosition()
{
    if (m_pCollisionObject)
        return m_pCollisionObject->m_vCenter;
    return ABaseEntity::GetBasePosition();
}

void AProp::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::SetMatrix(a_rcMatrix);
    if (m_pCollisionObject->IsOriented()) {
        TMatrix44 oMatrix = a_rcMatrix;
        oMatrix.ClearTranslation();
        m_pCollisionObject->SetMatrix(oMatrix);
    }
}

void AProp::Tick(TFLOAT a_fDeltaTime)
{
    AVisibleEntity::Tick(a_fDeltaTime);
}

TINT AProp::CreateManualAnimation(const TCHAR *a_szName)
{
    return GetModelComponent()->m_pModelInstance->m_pAnimInterface->GetAnimID(a_szName);
}

TAnimation *AProp::AddManualAnimation(TINT a_iAnim, TFLOAT a_fStart, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fBlendOut)
{
    TModelAnimInterface *pInterface = GetModelComponent()->m_pModelInstance->m_pAnimInterface;
    pInterface->StopAllAnims(0.15f);
    TAnimation *pAnimation = pInterface->AddAnim(a_iAnim, a_fTime, a_fBlendIn, a_fBlendOut);
    if (!pAnimation)
        return TNULL;
    if (a_fStart == -1.0f)
        pAnimation->SetTime(pAnimation->GetSequencePtr()->GetDuration());
    else
        pAnimation->SetTime(a_fStart);
    pAnimation->m_eState = TAnimation::STATE_BLENDING_IN;
    m_iLastAnimation = a_iAnim;
    return pAnimation;
}

TBOOL AProp::IsManualAnimationFinished(TINT a_iAnim)
{
    TModelAnimInterface *pInterface = GetModelComponent()->m_pModelInstance->m_pAnimInterface;
    TAnimation *pAnimation = pInterface->GetAnimation(a_iAnim);
    if (pAnimation && pAnimation->m_fTotalTime >= pAnimation->GetDuration()) {
        pInterface->StopAnim(a_iAnim, 0.15f);
        return TTRUE;
    }
    return TFALSE;
}

void AProp::KillManualAllAnimations()
{
    GetModelComponent()->m_pModelInstance->m_pAnimInterface->StopAllAnims(0.15f);
}

TAnimation *AProp::GetPlayingManualAnimation()
{
    TAnimation *pAnimation = GetModelComponent()->m_pModelInstance->m_pAnimInterface->GetAnimation(m_iLastAnimation);
    if (pAnimation && pAnimation->m_fTotalTime > 0.0f && pAnimation->m_fTotalTime < pAnimation->GetSequencePtr()->GetDuration())
        return pAnimation;
    return TNULL;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}

inline ACollisionObject *AProp::GetCollisionObject() { return m_pCollisionObject; }
inline const TCHAR *AProp::GetModelName() { return m_szMesh; }
inline TINT AProp::GetTargettingPriority() { return PRIORITY_Low; }
