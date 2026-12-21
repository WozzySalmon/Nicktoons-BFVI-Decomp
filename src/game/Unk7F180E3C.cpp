#include <new>
#include "toshi/TResource.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector3.h"
#include "toshi/TTransformObject.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVertexFactoryResourceInterface.h"

class TRenderContext {
public:
    virtual ~TRenderContext();
    virtual void SetModelViewMatrix(const TMatrix44 &a_rcMatrix);
    virtual void SetWorldViewMatrix(const TMatrix44 &a_rcMatrix);
    virtual void Update() = 0;

    TUINT8 m_aUnk[0x3c8];
};

extern const TQuaternion lbl_800CFE40 __asm__("lbl_800CFE40");
extern const TVector3 lbl_800CFF6C __asm__("_8TVector3.VEC_ZERO");

TDEFINE_CLASS_NORUNTIME(TVertexFactoryResourceInterface, TResource, 0x10000, 1);

TVertexFactoryResourceInterface::~TVertexFactoryResourceInterface() {}

TTransformObject::TTransformObject()
{
    m_bChanged = TTRUE;
    SetEulerOrder(2, 1, 0);
    SetMode(MODE_QUAT);
    SetQuat(lbl_800CFE40);
    SetTranslate(lbl_800CFF6C);
    m_vScale.Set(1.0f, 1.0f, 1.0f);
}

TTransformObject::~TTransformObject() {}

TINT TTransformObject::SetMode(TINT a_eMode)
{
    TINT eOldMode = m_eMode;
    m_eMode = a_eMode;
    m_bChanged = TTRUE;
    return eOldMode;
}

void TTransformObject::SetQuat(const TQuaternion &a_rcQuat)
{
    SetMode(MODE_QUAT);
    *(TQuaternion *)&m_Matrix = a_rcQuat;
    m_bChanged = TTRUE;
}

void TTransformObject::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    SetMode(MODE_MATRIX);
    m_Matrix = a_rcMatrix;
    m_vTranslation = *(const TVector3 *)&a_rcMatrix.m_f41;
    m_bChanged = TTRUE;
}

void TTransformObject::SetTranslate(const TVector3 &a_rcTranslation)
{
    m_vTranslation = a_rcTranslation;
    if (m_eMode == MODE_MATRIX)
        *(TVector3 *)&m_Matrix.m_f41 = m_vTranslation;
    m_bChanged = TTRUE;
}

void TTransformObject::SetEulerOrder(TINT a_eX, TINT a_eY, TINT a_eZ)
{
    m_aEulerOrder[0] = a_eX;
    m_aEulerOrder[1] = a_eY;
    m_aEulerOrder[2] = a_eZ;
}

void TTransformObject::GetLocalMatrixImp(TMatrix44 &a_rOutMatrix)
{
    if (m_eMode == MODE_QUAT) {
        a_rOutMatrix.SetFromQuaternion(*(TQuaternion *)&m_Matrix);
        *(TVector3 *)&a_rOutMatrix.m_f41 = GetTranslation();
        a_rOutMatrix.Scale(m_vScale.x, m_vScale.y, m_vScale.z);
    } else if (m_eMode == MODE_EULER) {
        a_rOutMatrix.Identity();
        *(TVector3 *)&a_rOutMatrix.m_f41 = GetTranslation();
        for (TINT i = 0; i < 3; i++) {
            TUINT8 eAxis = m_aEulerOrder[i];
            if (eAxis == 0)
                a_rOutMatrix.RotateX(((TVector3 *)&m_Matrix)->x);
            else if (eAxis == 1)
                a_rOutMatrix.RotateY(((TVector3 *)&m_Matrix)->y);
            else if (eAxis == 2)
                a_rOutMatrix.RotateZ(((TVector3 *)&m_Matrix)->z);
        }
        a_rOutMatrix.Scale(m_vScale.x, m_vScale.y, m_vScale.z);
    } else {
        a_rOutMatrix = m_Matrix;
    }
}

void TTransformObject::Push()
{
    TMatrixStack &rTransforms = TRenderInterface::GetSingleton()->m_oMatrixStack;
    TMatrix44 *pPrevTransform = &rTransforms.Top();
    rTransforms.PushNull();
    TMatrix44 *pPushTransform = &rTransforms.Top();

    if (m_eMode == MODE_QUAT) {
        pPushTransform->PushQuaternion(*(TQuaternion *)&m_Matrix, *pPrevTransform, m_vTranslation);
        pPushTransform->Scale(m_vScale.x, m_vScale.y, m_vScale.z);
    } else if (m_eMode == MODE_EULER) {
        *pPushTransform = *pPrevTransform;
        TMatrix44::TransformVector(pPushTransform->GetTranslation3(), *pPushTransform, GetTranslation());
        for (TINT i = 0; i < 3; i++) {
            TUINT8 eAxis = m_aEulerOrder[i];
            if (eAxis == 0)
                pPushTransform->RotateX(((TVector3 *)&m_Matrix)->x);
            else if (eAxis == 1)
                pPushTransform->RotateY(((TVector3 *)&m_Matrix)->y);
            else if (eAxis == 2)
                pPushTransform->RotateZ(((TVector3 *)&m_Matrix)->z);
        }
        pPushTransform->Scale(m_vScale.x, m_vScale.y, m_vScale.z);
    } else {
        pPushTransform->Multiply(*pPrevTransform, m_Matrix);
    }

    TRenderInterface::GetSingleton()->GetCurrentContext()->SetModelViewMatrix(rTransforms.Top());
    m_bChanged = TTRUE;
}

void TTransformObject::Pop()
{
    TRenderInterface *pRender = TRenderInterface::GetSingleton();
    TMatrixStack &rTransforms = pRender->m_oMatrixStack;
    rTransforms.Pop();
    pRender->GetCurrentContext()->SetModelViewMatrix(rTransforms.Top());
    m_bChanged = TTRUE;
}

void TMatrixStack::PushNull()
{
    m_iTop++;
}

TVertexFactoryResourceInterface::TVertexFactoryResourceInterface()
    : m_uiNumPools(0), m_uiMaxStaticVertices(0), m_uiFlags(0)
{
}

TBOOL TVertexFactoryResourceInterface::Create(TVertexFactoryFormat *a_pVertexFormat,
                                               TUINT16 a_uiMaxStaticVertices, TUINT32 a_uiFlags)
{
    m_VertexFormat = *a_pVertexFormat;
    m_uiMaxStaticVertices = a_uiMaxStaticVertices;
    m_uiFlags = a_uiFlags;
    return TResource::Create();
}

TVertexPoolResourceInterface *TVertexFactoryResourceInterface::CreatePool(TUINT16 a_uiMaxStaticVertices,
                                                                          TUINT32 a_uiFlags)
{
    m_uiNumPools += 1;
    return TNULL;
}
