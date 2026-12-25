// AModelInstance, a model in the world.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACamera.h"
#include "game/AModelInstance.h"
#include "game/AModel.h"
#include "game/ABreakpointComponent.h"
#include "game/ASoundBreakpointComponent.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACameraManager.h"
#include "game/AWorldLight.h"
#include "toshi/TMath.h"
#include "toshi/TModel.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TRenderContext.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TSkeleton.h"
#include "toshi/TSphere.h"
#include "toshi/TModelSceneObject.h"

TINT g_iNumModelsDrawn = 0;                // how many were drawn
TINT g_iUnusedModelInstance = 0;
AModelInstance *g_pDrawLaterModel = TNULL; // the one to draw later

// Draws the meshes with the instance's light.
void RenderModelInstance(TModelInstance *a_pInstance, void *a_pUserData);

static inline void UnpackColour(TUINT32 a_uiColour, TFLOAT &a_rfR, TFLOAT &a_rfG, TFLOAT &a_rfB)
{
    a_rfR = (a_uiColour >> 24) * (1.0f / 255.0f);
    a_rfG = ((a_uiColour >> 16) & 0xFF) * (1.0f / 255.0f);
    a_rfB = ((a_uiColour >> 8) & 0xFF) * (1.0f / 255.0f);
}

inline TINT TModelAnimInterface::GetAnimationCount() const
{
    if (!m_pSkeleton)
        return 0;
    return m_pSkeleton->GetAnimationCount();
}

static inline void SetRow(TMatrix44 &a_rMatrix, BASISVECTOR a_eRow, const TVector4 &a_rcVec)
{
    a_rMatrix.AsBasisVector4(a_eRow) = a_rcVec;
}

AModelInstance::AModelInstance(AModel *a_pModel, TBOOL a_bSounds)
    : m_vFacing(0.0f, 0.0f, 0.0f, 0.0f), m_vScale(1.0f, 1.0f, 1.0f, 1.0f), m_vLightDirection(1.0f, 0.0f, 0.0f, 0.0f), m_fFacingAngle(0.0f),
      m_pModel(a_pModel), m_pAnimInterface(TNULL), m_pSceneObject(TNULL), m_pCollisionInstance(TNULL), m_pSoundBreakpoints(TNULL), m_pBreakpoints(TNULL), m_uiFlags(0x1101)
{
    m_pAnimInterface = new TModelAnimInterface();
    if (a_bSounds)
        m_pSoundBreakpoints = new ASoundBreakpointComponent(this);
    m_pBreakpoints = new ABreakpointComponent(this);
    m_uiLightColour = 0xA3A3A300;
    m_uiAmbientColour = 0xA3A3A300;
}

AModelInstance::~AModelInstance()
{
    ReleaseSceneObject();
    delete m_pSoundBreakpoints;
    delete m_pBreakpoints;
    delete m_pAnimInterface;
}

void AModelInstance::SetSceneObject(TModelSceneObject *a_pSceneObject)
{
    m_pSceneObject = a_pSceneObject;
    TModelInstance *pModelInstance = a_pSceneObject->m_pModelInstance;
    pModelInstance->m_fnCustomRenderCb = RenderModelInstance;
    pModelInstance->m_pCustomRenderCbUserData = this;
    m_pAnimInterface->SetSkeletonInstance(pModelInstance->m_pSkeletonInstance);
    if (m_pModel->m_pCollision != TNULL) {
        m_pCollisionInstance = new ACollisionModelInstance();
        m_pCollisionInstance->Create(m_pModel->m_pCollision, a_pSceneObject);
    }
    if (m_pSoundBreakpoints != TNULL)
        m_pSoundBreakpoints->PatchAnimIDs();
}

void AModelInstance::ReleaseSceneObject()
{
    delete m_pCollisionInstance;
    m_pCollisionInstance = TNULL;
    m_pSceneObject->Delete();
    m_pSceneObject = TNULL;
    if (m_pAnimInterface)
        m_pAnimInterface->SetSkeletonInstance(TNULL);
}

void AModelInstance::Render()
{
    if (m_pSceneObject && IsFlagged(FLAG_Visible)) {
        UpdateFacing();
        if (IsFlagged(FLAG_DrawnLater))
            g_pDrawLaterModel = this;
        else
            CullAndRender(m_pSceneObject);
    }
}

void AModelInstance::UpdateAnimation(TFLOAT a_fDeltaTime)
{
    if (!IsFlagged(FLAG_NoAnimation) && m_pAnimInterface->GetAnimationCount() > 0) {
        if (m_pSoundBreakpoints && m_pSoundBreakpoints->m_pTable)
            m_pSoundBreakpoints->Update();
        if (!m_pBreakpoints->m_oList.IsEmpty())
            m_pBreakpoints->TickImp();
    }
    m_pSceneObject->Update(a_fDeltaTime);
}

void AModelInstance::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    if (m_pSceneObject)
        m_pSceneObject->m_TransformObject.SetMatrix(a_rcMatrix);
}

void AModelInstance::GetMatrix(TMatrix44 &a_rOut)
{
    a_rOut = m_pSceneObject->m_TransformObject.m_Matrix;
}

void AModelInstance::SetPosition(const TVector4 &a_rcPosition)
{
    TMatrix44 oMatrix;
    GetMatrix(oMatrix);
    oMatrix.GetTranslation() = a_rcPosition;
    SetMatrix(oMatrix);
}

void AModelInstance::GetPosition(TVector4 &a_rvPosition)
{
    TMatrix44 oMatrix;
    GetMatrix(oMatrix);
    a_rvPosition = oMatrix.GetTranslation();
}

TINT AModelInstance::GetNode(const TCHAR *a_szBone)
{
    TSkeletonInstance *pSkeleton = m_pAnimInterface->m_pSkeleton;
    if (pSkeleton)
        return pSkeleton->GetBoneID(a_szBone);
    return -1;
}

void AModelInstance::GetScaledBoneTransform(TINT a_iNode, TMatrix44 *a_pMatrix)
{
    TSkeletonInstance *pSkeleton = m_pAnimInterface->m_pSkeleton;
    if (pSkeleton) {
        pSkeleton->GetBoneTransformCurrent(a_iNode, *a_pMatrix);
        a_pMatrix->GetTranslation().Multiply(m_vScale);
    }
}

void AModelInstance::GetBoneMatrix(TINT a_iNode, TMatrix44 *a_pMatrix)
{
    TSkeletonInstance *pSkeleton = m_pAnimInterface->m_pSkeleton;
    if (pSkeleton) {
        TMatrix44 oBone;
        pSkeleton->GetBoneTransformCurrent(a_iNode, oBone);
        oBone.GetTranslation().Multiply(m_vScale);
        *a_pMatrix = m_pSceneObject->m_TransformObject.m_Matrix;
        a_pMatrix->Multiply(oBone);
    }
}

TBOOL AModelInstance::HasFacingAngle() const
{
    return m_fFacingAngle != 0.0f;
}

void AModelInstance::FaceCamera()
{
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    if (m_vFacing.MagnitudeSq() < 0.01f) {
        TVector4 vRight = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_RIGHT);
        vRight.w = 1.0f;
        TVector4 vUp = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
        vUp.Negate3(vUp);
        vUp.w = 1.0f;
        TVector4 vForward = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
        vRight.Negate3(vRight);
        vForward.Negate3(vForward);
        vForward.w = 1.0f;
        oMatrix.SetBasisVector(BASISVECTOR_RIGHT, vRight);
        oMatrix.SetBasisVector(BASISVECTOR_UP, vUp);
        oMatrix.SetBasisVector(BASISVECTOR_FORWARD, vForward);
    } else {
        TVector4 vCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
        TVector4 vDirection = vCamera;
        TVector4 vPosition;
        GetPosition(vPosition);
        vDirection.x -= vPosition.x;
        vDirection.y -= vPosition.y;
        vDirection.z -= vPosition.z;
        vDirection.Normalise();
        if (TMath::Abs(TVector4::DotProduct3(m_vFacing, vDirection)) > 0.99f) {
            TVector4 vUp = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
            vUp.Negate3();
            vUp.w = 1.0f;
            oMatrix.LookAtDirection(vDirection, vUp);
        } else {
            oMatrix.LookAtDirection(m_vFacing, vDirection);
            oMatrix.AsBasisVector4(BASISVECTOR_RIGHT).Negate3(oMatrix.AsBasisVector4(BASISVECTOR_RIGHT));
            oMatrix.AsBasisVector4(BASISVECTOR_UP).Negate3();
        }
    }
    if (m_fFacingAngle != 0.0f)
        oMatrix.RotateZ2(m_fFacingAngle);
    GetPosition(oMatrix.GetTranslation());
    SetMatrix(oMatrix);
}

void AModelInstance::UpdateFacing()
{
    if (m_uiFlags & FLAG_FacesCamera)
        FaceCamera();
}

void AModelInstance::SetUseOwnLight(TBOOL a_bFlag)
{
    if (a_bFlag)
        m_uiFlags |= FLAG_OwnLight;
    else
        m_uiFlags &= ~FLAG_OwnLight;
}

void AModelInstance::SetLightDirection(const TVector4 &a_rcDirection)
{
    m_vLightDirection.Set(a_rcDirection.x, a_rcDirection.y, a_rcDirection.z, 1.0f);
    m_vLightDirection.w = 0.0f;
}

void AModelInstance::SetLightColour(TUINT32 a_uiColour)
{
    m_uiLightColour = a_uiColour;
}

void AModelInstance::SetUseOwnAmbient(TBOOL a_bFlag)
{
    if (a_bFlag)
        m_uiFlags |= FLAG_OwnAmbient;
    else
        m_uiFlags &= ~FLAG_OwnAmbient;
}

void AModelInstance::SetAmbientColour(TUINT32 a_uiColour)
{
    m_uiAmbientColour = a_uiColour;
}

void AModelInstance::ApplyOwnLight()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TMatrix44 oDirection = TMatrix44::ZERO;
    TMatrix44 oColour = TMatrix44::ZERO;
    TFLOAT fR, fG, fB;
    UnpackColour(m_uiLightColour, fR, fG, fB);
    TVector4 vColour(fR, fG, fB, 0.0f);
    SetRow(oDirection, BASISVECTOR_RIGHT, m_vLightDirection);
    pRenderer->SetLightDirectionMatrix(oDirection);
    SetRow(oColour, BASISVECTOR_RIGHT, vColour);
    pRenderer->SetLightColourMatrix(oColour);
}

void AModelInstance::ApplyWorldLight()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TMatrix44 oDirection = TMatrix44::ZERO;
    TMatrix44 oColour = TMatrix44::ZERO;
    AWorldLight *pWorld = AWorldLight::ms_pSingleton;
    if (pWorld) {
        TFLOAT fR, fG, fB;
        UnpackColour(pWorld->m_uiColour, fR, fG, fB);
        TVector4 vColour(fR, fG, fB, 0.0f);
        SetRow(oDirection, BASISVECTOR_RIGHT, pWorld->m_vDirection);
        SetRow(oColour, BASISVECTOR_RIGHT, vColour);
    } else {
        TVector4 vDirection(0.0f, -1.0f, 0.0f, 0.0f);
        SetRow(oDirection, BASISVECTOR_RIGHT, vDirection);
        TVector4 vColour(1.0f, 1.0f, 1.0f, 0.0f);
        SetRow(oColour, BASISVECTOR_RIGHT, vColour);
    }
    pRenderer->SetLightDirectionMatrix(oDirection);
    pRenderer->SetLightColourMatrix(oColour);
}

void AModelInstance::ApplyOwnAmbient()
{
    TFLOAT fR, fG, fB;
    UnpackColour(m_uiAmbientColour, fR, fG, fB);
    TRenderInterface::GetSingleton()->GetCurrentContext()->SetAmbientColour(fR, fG, fB);
}

void AModelInstance::ApplyWorldAmbient()
{
    AWorldLight *pWorld = AWorldLight::ms_pSingleton;
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    if (pWorld) {
        TFLOAT *pfColour = pWorld->m_pMain->m_pColour;
        pRenderer->GetCurrentContext()->SetAmbientColour(pfColour[0], pfColour[1], pfColour[2]);
    } else {
        pRenderer->GetCurrentContext()->SetAmbientColour(1.0f, 1.0f, 1.0f);
    }
}

TBOOL AModelInstance::CullAndRender(TModelSceneObject *a_pSceneObject)
{
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    const TSphere &rcBounding = a_pSceneObject->m_pModelInstance->GetModel()->m_LODs[0].m_BoundingSphere;
    const TVector3 &rcScale = a_pSceneObject->m_TransformObject.m_vScale;
    TSphere oBounding(TVector3(rcBounding.m_Origin.x * rcScale.x, rcBounding.m_Origin.y * rcScale.y, rcBounding.m_Origin.z * rcScale.z), rcBounding.m_fRadius);
    oBounding.m_fRadius *= TMath::Max(a_pSceneObject->m_TransformObject.m_vScale.x, a_pSceneObject->m_TransformObject.m_vScale.y, a_pSceneObject->m_TransformObject.m_vScale.z);
    oBounding.m_fRadius *= TMath::Max(m_vScale.x, m_vScale.y, m_vScale.z);
    TVector3 &rvOrigin = oBounding.m_Origin;
    TTransformObject &rTransform = a_pSceneObject->m_TransformObject;
    TMatrix44::TransformVector(rvOrigin, rTransform.GetLocalMatrix(), rvOrigin);
    if (oBounding.m_fRadius > 0.0f) {
        if (!TRenderContext::CullSphereToFrustumSimple(oBounding, pContext->GetWorldPlanes(), 6))
            return TFALSE;
    }
    g_iNumModelsDrawn++;
    a_pSceneObject->m_pModelInstance->SetLOD(0);
    pContext->m_fAlphaBlend = 1.0f;
    a_pSceneObject->m_TransformObject.Push();
    if (m_pSceneObject->m_eFlags & TModelSceneObject::FLAGS_OPACITY)
        pContext->m_fAlphaBlend = m_pSceneObject->m_fOpacity;
    a_pSceneObject->m_pModelInstance->m_fnCustomRenderCb(a_pSceneObject->m_pModelInstance, a_pSceneObject->m_pModelInstance->m_pCustomRenderCbUserData);
    a_pSceneObject->m_TransformObject.Pop();
    return TTRUE;
}

// Left out by the linker; its constant is still there.
static TSTRIPPED TFLOAT AModelInstance_Stripped() { return -1.0f; }
