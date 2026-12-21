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
extern const TVector3 lbl_800CFF6C __asm__("lbl_800CFF6C");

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

TVertexPoolResourceInterface *TVertexFactoryResourceInterface::CreatePool(TUINT16 a_uiMaxStaticVertices,
                                                                          TUINT32 a_uiFlags)
{
    m_uiNumPools += 1;
    return TNULL;
}
