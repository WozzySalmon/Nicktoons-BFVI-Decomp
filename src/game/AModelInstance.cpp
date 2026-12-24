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
#include "game/TUnk7F033410.h"
#include "toshi/TMath.h"
#include "toshi/TModel.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TRenderContext.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TSkeleton.h"
#include "toshi/TSphere.h"
#include "toshi/Unk7F17BC10.h"

extern AModelInstance *lbl_80135130 __asm__("lbl_80135130"); // the one to draw later
extern TINT lbl_80135128 __asm__("lbl_80135128");            // how many were drawn

// Draws the meshes with the instance's light.
void fn_7F0289B8(TModelInstance *a_pInstance, void *a_pUserData) __asm__("fn_7F0289B8");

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
      m_pUnk44(a_pModel), m_pUnk48(TNULL), m_pUnk4C(TNULL), m_pUnk50(TNULL), m_pUnk54(TNULL), m_pUnk58(TNULL), m_uiUnk5C(0x1101)
{
    m_pUnk48 = new TModelAnimInterface();
    if (a_bSounds)
        m_pUnk54 = new ASoundBreakpointComponent(this);
    m_pUnk58 = new ABreakpointComponent(this);
    m_uiLightColour = 0xA3A3A300;
    m_uiAmbientColour = 0xA3A3A300;
}

AModelInstance::~AModelInstance()
{
    Unk7F0266B4();
    delete m_pUnk54;
    delete m_pUnk58;
    delete m_pUnk48;
}

void AModelInstance::Unk7F026618(TUnk7F17BC10 *a_pUnk)
{
    m_pUnk4C = a_pUnk;
    TModelInstance *pModelInstance = a_pUnk->m_pModelInstance;
    pModelInstance->m_fnCustomRenderCb = fn_7F0289B8;
    pModelInstance->m_pCustomRenderCbUserData = this;
    m_pUnk48->SetSkeletonInstance(pModelInstance->m_pSkeletonInstance);
    if (m_pUnk44->m_pCollision != TNULL) {
        m_pUnk50 = new ACollisionModelInstance();
        m_pUnk50->Create(m_pUnk44->m_pCollision, a_pUnk);
    }
    if (m_pUnk54 != TNULL)
        m_pUnk54->PatchAnimIDs();
}

void AModelInstance::Unk7F0266B4()
{
    delete m_pUnk50;
    m_pUnk50 = TNULL;
    m_pUnk4C->Delete();
    m_pUnk4C = TNULL;
    if (m_pUnk48)
        m_pUnk48->SetSkeletonInstance(TNULL);
}

void AModelInstance::Unk7F026718()
{
    if (m_pUnk4C && IsFlagged(FLAG_Visible)) {
        Unk7F026F7C();
        if (IsFlagged(FLAG_DrawnLater))
            lbl_80135130 = this;
        else
            Unk7F027668(m_pUnk4C);
    }
}

void AModelInstance::Unk7F0267A0(TFLOAT a_fDeltaTime)
{
    if (!IsFlagged(FLAG_NoAnimation) && m_pUnk48->GetAnimationCount() > 0) {
        if (m_pUnk54 && m_pUnk54->m_pTable)
            m_pUnk54->Update();
        if (!m_pUnk58->m_oList.IsEmpty())
            m_pUnk58->TickImp();
    }
    m_pUnk4C->Update(a_fDeltaTime);
}

void AModelInstance::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    if (m_pUnk4C)
        m_pUnk4C->m_TransformObject.SetMatrix(a_rcMatrix);
}

void AModelInstance::Unk7F02688C(TMatrix44 &a_rOut)
{
    a_rOut = m_pUnk4C->m_TransformObject.m_Matrix;
}

void AModelInstance::Unk7F0268FC(const TVector4 &a_rcPosition)
{
    TMatrix44 oMatrix;
    Unk7F02688C(oMatrix);
    oMatrix.GetTranslation() = a_rcPosition;
    SetMatrix(oMatrix);
}

void AModelInstance::GetPosition(TVector4 &a_rvPosition)
{
    TMatrix44 oMatrix;
    Unk7F02688C(oMatrix);
    a_rvPosition = oMatrix.GetTranslation();
}

TINT AModelInstance::GetNode(const TCHAR *a_szBone)
{
    TSkeletonInstance *pSkeleton = m_pUnk48->m_pSkeleton;
    if (pSkeleton)
        return pSkeleton->GetBoneID(a_szBone);
    return -1;
}

void AModelInstance::GetScaledBoneTransform(TINT a_iNode, TMatrix44 *a_pMatrix)
{
    TSkeletonInstance *pSkeleton = m_pUnk48->m_pSkeleton;
    if (pSkeleton) {
        pSkeleton->GetBoneTransformCurrent(a_iNode, *a_pMatrix);
        a_pMatrix->GetTranslation().Multiply(m_vScale);
    }
}

void AModelInstance::GetBoneMatrix(TINT a_iNode, TMatrix44 *a_pMatrix)
{
    TSkeletonInstance *pSkeleton = m_pUnk48->m_pSkeleton;
    if (pSkeleton) {
        TMatrix44 oBone;
        pSkeleton->GetBoneTransformCurrent(a_iNode, oBone);
        oBone.GetTranslation().Multiply(m_vScale);
        *a_pMatrix = m_pUnk4C->m_TransformObject.m_Matrix;
        a_pMatrix->Multiply(oBone);
    }
}

TBOOL AModelInstance::HasFacingAngle() const
{
    return m_fFacingAngle != 0.0f;
}

void AModelInstance::Unk7F026B78()
{
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    if (m_vFacing.MagnitudeSq() < 0.01f) {
        TVector4 vRight = lbl_80135134->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_RIGHT);
        vRight.w = 1.0f;
        TVector4 vUp = lbl_80135134->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
        vUp.Negate3();
        vUp.w = 1.0f;
        TVector4 vForward = lbl_80135134->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
        vRight.Negate3();
        vForward.Negate3();
        vForward.w = 1.0f;
        SetRow(oMatrix, BASISVECTOR_RIGHT, vRight);
        oMatrix.AsBasisVector4(BASISVECTOR_RIGHT).w = 0.0f;
        SetRow(oMatrix, BASISVECTOR_UP, vUp);
        oMatrix.AsBasisVector4(BASISVECTOR_UP).w = 0.0f;
        SetRow(oMatrix, BASISVECTOR_FORWARD, vForward);
        oMatrix.AsBasisVector4(BASISVECTOR_FORWARD).w = 0.0f;
    } else {
        TVector4 vCamera = lbl_80135134->GetCurrentCamera()->GetMatrix().GetTranslation();
        TVector4 vDirection = vCamera;
        TVector4 vPosition;
        GetPosition(vPosition);
        vDirection.x -= vPosition.x;
        vDirection.y -= vPosition.y;
        vDirection.z -= vPosition.z;
        vDirection.Normalise();
        if (TMath::Abs(TVector4::DotProduct3(m_vFacing, vDirection)) > 0.99f) {
            TVector4 vUp = lbl_80135134->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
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
        oMatrix.Unk7F293358(m_fFacingAngle);
    GetPosition(oMatrix.GetTranslation());
    SetMatrix(oMatrix);
}

void AModelInstance::Unk7F026F7C()
{
    if (m_uiUnk5C & FLAG_FacesCamera)
        Unk7F026B78();
}

void AModelInstance::Unk7F026FA8(TBOOL a_bFlag)
{
    if (a_bFlag)
        m_uiUnk5C |= FLAG_OwnLight;
    else
        m_uiUnk5C &= ~FLAG_OwnLight;
}

void AModelInstance::Unk7F026FD0(const TVector4 &a_rcDirection)
{
    m_vLightDirection.Set(a_rcDirection.x, a_rcDirection.y, a_rcDirection.z, 1.0f);
    m_vLightDirection.w = 0.0f;
}

void AModelInstance::Unk7F027008(TUINT32 a_uiColour)
{
    m_uiLightColour = a_uiColour;
}

void AModelInstance::Unk7F027010(TBOOL a_bFlag)
{
    if (a_bFlag)
        m_uiUnk5C |= FLAG_OwnAmbient;
    else
        m_uiUnk5C &= ~FLAG_OwnAmbient;
}

void AModelInstance::Unk7F027038(TUINT32 a_uiColour)
{
    m_uiAmbientColour = a_uiColour;
}

void AModelInstance::Unk7F027040()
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

void AModelInstance::Unk7F027260()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TMatrix44 oDirection = TMatrix44::ZERO;
    TMatrix44 oColour = TMatrix44::ZERO;
    TUnk7F033410 *pWorld = TUnk7F033410::ms_pSingleton;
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

void AModelInstance::Unk7F027508()
{
    TFLOAT fR, fG, fB;
    UnpackColour(m_uiAmbientColour, fR, fG, fB);
    TRenderInterface::GetSingleton()->GetCurrentContext()->SetAmbientColour(fR, fG, fB);
}

void AModelInstance::Unk7F0275D4()
{
    TUnk7F033410 *pWorld = TUnk7F033410::ms_pSingleton;
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    if (pWorld) {
        TFLOAT *pfColour = pWorld->m_pMain->m_pColour;
        pRenderer->GetCurrentContext()->SetAmbientColour(pfColour[0], pfColour[1], pfColour[2]);
    } else {
        pRenderer->GetCurrentContext()->SetAmbientColour(1.0f, 1.0f, 1.0f);
    }
}

TBOOL AModelInstance::Unk7F027668(TUnk7F17BC10 *a_pUnk)
{
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    const TSphere &rcBounding = a_pUnk->m_pModelInstance->GetModel()->m_LODs[0].m_BoundingSphere;
    const TVector3 &rcScale = a_pUnk->m_TransformObject.m_vScale;
    TSphere oBounding(TVector3(rcBounding.m_Origin.x * rcScale.x, rcBounding.m_Origin.y * rcScale.y, rcBounding.m_Origin.z * rcScale.z), rcBounding.m_fRadius);
    oBounding.m_fRadius *= TMath::Max(a_pUnk->m_TransformObject.m_vScale.x, a_pUnk->m_TransformObject.m_vScale.y, a_pUnk->m_TransformObject.m_vScale.z);
    oBounding.m_fRadius *= TMath::Max(m_vScale.x, m_vScale.y, m_vScale.z);
    TVector3 &rvOrigin = oBounding.m_Origin;
    TTransformObject &rTransform = a_pUnk->m_TransformObject;
    TMatrix44::TransformVector(rvOrigin, rTransform.GetLocalMatrix(), rvOrigin);
    if (oBounding.m_fRadius > 0.0f) {
        if (!TRenderContext::CullSphereToFrustumSimple(oBounding, pContext->GetWorldPlanes(), 6))
            return TFALSE;
    }
    lbl_80135128++;
    a_pUnk->m_pModelInstance->SetLOD(0);
    pContext->m_fUnk3B0 = 1.0f;
    a_pUnk->m_TransformObject.Push();
    if (m_pUnk4C->m_eFlags & TUnk7F17BC10::FLAGS_OPACITY)
        pContext->m_fUnk3B0 = m_pUnk4C->m_fOpacity;
    a_pUnk->m_pModelInstance->m_fnCustomRenderCb(a_pUnk->m_pModelInstance, a_pUnk->m_pModelInstance->m_pCustomRenderCbUserData);
    a_pUnk->m_TransformObject.Pop();
    return TTRUE;
}

// Left out by the linker; its constant is still there.
static TSTRIPPED TFLOAT AModelInstance_Stripped() { return -1.0f; }
