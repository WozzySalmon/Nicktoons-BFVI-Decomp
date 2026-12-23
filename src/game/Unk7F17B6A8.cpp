// Registers class TIndexFactoryResourceInterface.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TCameraObject.h"
#include "toshi/TManagedModel.h"
#include "toshi/TStringManager.h"
#include "toshi/TModel.h"
#include "toshi/TIndexFactoryResourceInterface.h"
#include "toshi/TRenderInterface.h"

TDEFINE_CLASS_NORUNTIME(TIndexFactoryResourceInterface, TResource, 0x10000, 1);

class TModelInstance;
class TRenderInterface;

extern "C" TFLOAT fn_7F1E8EE8(TFLOAT a_fValue);

class TUnk7F17BC10 {
public:
    enum FLAGS {
        FLAGS_SKELETON_UPDATE = 1,
        FLAGS_DISTANCE_CULLING = 2,
        FLAGS_OPACITY = 4,
        FLAGS_HAS_INSTANCE = 8
    };

    TUnk7F17BC10();
    ~TUnk7F17BC10();
    TBOOL Create(TManagedModel *a_pModelRef);

    TManagedModel *m_pModelRef;         // 0x0
    TModelInstance *m_pModelInstance;   // 0x4
    TUINT8 m_aUnk08[8];                 // 0x8
    TTransformObject m_TransformObject; // 0x10
    TUINT32 m_eFlags;                   // 0xC0
    TINT8 m_aTextureStages[4];          // 0xC4
    TUINT8 m_aTextureAlphas[4];         // 0xC8
    TFLOAT m_fFadeStart;                // 0xCC
    TFLOAT m_fFadeEnd;                  // 0xD0
    TFLOAT m_fFadeRangeInv;             // 0xD4
    TFLOAT m_fOpacity;                  // 0xD8
    TFLOAT m_fShadeCoeff;               // 0xDC
};

template <class T>
static inline const T &CamMax(const T &a_rA, const T &a_rB)
{
    if (!(a_rA >= a_rB))
        return a_rB;
    return a_rA;
}

template <class T>
static inline const T &CamMin(const T &a_rA, const T &a_rB)
{
    if (!(a_rA <= a_rB))
        return a_rB;
    return a_rA;
}

static inline TFLOAT DegToRad(TFLOAT a_fDeg)
{
    return a_fDeg * ((1.0f / 180.0f) * 3.1415927f);
}

TCameraObject::TCameraObject()
    : m_fNear(1.0f), m_fFar(100.0f), m_fFOV(DegToRad(90.0f)), m_eScaling(FOV_SCALING_TYPE_HORIZONTAL), m_eMode(0),
      m_fCentreX(0.5f), m_fCentreY(0.5f)
{
    m_bEnabled = TTRUE;
    m_fUnkD4 = 1.0f;
}

TIndexFactoryResourceInterface::~TIndexFactoryResourceInterface() {}

TFLOAT TCameraObject::SetNear(TFLOAT a_fNear)
{
    TFLOAT fOld = m_fNear;
    m_fNear = a_fNear;
    return fOld;
}

TFLOAT TCameraObject::SetFar(TFLOAT a_fFar)
{
    TFLOAT fOld = m_fFar;
    m_fFar = a_fFar;
    return fOld;
}

TFLOAT TCameraObject::GetNear()
{
    return m_fNear;
}

TFLOAT TCameraObject::GetFar()
{
    return m_fFar;
}

TINT TCameraObject::GetScaling()
{
    return m_eScaling;
}

TFLOAT TCameraObject::GetFOV()
{
    return m_fFOV;
}

TFLOAT TCameraObject::SetFOV(TFLOAT a_fFOV)
{
    TFLOAT fOld = m_fFOV;
    a_fFOV = CamMax(DegToRad(1.0f), a_fFOV);
    a_fFOV = CamMin(DegToRad(180.0f), a_fFOV);
    m_fFOV = a_fFOV;
    return fOld;
}

TFLOAT TCameraObject::SetProjectionCentreX(TFLOAT a_fCentreX)
{
    TFLOAT fOld = m_fCentreX;
    a_fCentreX = CamMax(CamMin(a_fCentreX, 1.0f), 0.0f);
    m_fCentreX = a_fCentreX;
    return fOld;
}

TFLOAT TCameraObject::SetProjectionCentreY(TFLOAT a_fCentreY)
{
    TFLOAT fOld = m_fCentreY;
    a_fCentreY = CamMax(CamMin(a_fCentreY, 1.0f), 0.0f);
    m_fCentreY = a_fCentreY;
    return fOld;
}

void TCameraObject::Render()
{
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();

    if (m_bEnabled) {
        TRenderContext::PROJECTIONPARAMS oParams;
        oParams = pContext->GetProjectionParams();
        const TRenderContext::VIEWPORTPARAMS &rViewport = pContext->GetViewportParams();
        oParams.m_Centre.x = rViewport.fWidth * GetProjectionCentreX();
        oParams.m_Centre.y = rViewport.fHeight * GetProjectionCentreY();

        if (GetScaling() == FOV_SCALING_TYPE_HORIZONTAL) {
            TFLOAT fTan = fn_7F1E8EE8(GetFOV() * 0.5f);
            oParams.m_Proj.x = (rViewport.fWidth * 0.5f) / fTan;
            oParams.m_Proj.y = oParams.m_Proj.x;
            if (m_eMode == 0)
                oParams.m_Proj.y *= TRenderInterface::GetSingleton()->GetPixelAspectRatio();
        } else {
            TFLOAT fTan = fn_7F1E8EE8(GetFOV() * 0.5f);
            oParams.m_Proj.y = (rViewport.fHeight * 0.5f) / fTan;
            oParams.m_Proj.x = oParams.m_Proj.y;
            if (m_eMode == 0)
                oParams.m_Proj.x *= 1.0f / TRenderInterface::GetSingleton()->GetPixelAspectRatio();
        }

        oParams.m_fNearClip = GetNear();
        oParams.m_fFarClip = GetFar();
        oParams.m_fUnk18 = m_fUnkD4;
        pContext->SetProjectionParams(oParams);

        if (m_eMode == 0)
            pContext->SetCameraMode(0);
        else if (m_eMode == 1)
            pContext->SetCameraMode(1);

        TMatrix44 oMatrix = GetTransformObject().GetLocalMatrix();
        oMatrix.InvertOrthogonal();
        pContext->SetWorldViewMatrix(oMatrix);
        pContext->SetModelViewMatrix(oMatrix);
        pContext->Update();
    }
}

TUnk7F17BC10::TUnk7F17BC10() : m_pModelRef(TNULL), m_pModelInstance(TNULL), m_eFlags(0)
{
    m_fOpacity = 1.0f;
    m_eFlags = FLAGS_SKELETON_UPDATE | FLAGS_DISTANCE_CULLING;
    m_fShadeCoeff = 0.0f;
}

TBOOL TUnk7F17BC10::Create(TManagedModel *a_pModelRef)
{
    m_eFlags |= FLAGS_HAS_INSTANCE;
    m_pModelRef = a_pModelRef;
    m_pModelInstance = a_pModelRef->GetModel()->CreateInstance();
    m_aTextureStages[0] = 0;
    m_aTextureStages[1] = -1;
    m_aTextureStages[2] = -1;
    m_aTextureStages[3] = -1;
    m_aTextureAlphas[0] = 0x80;
    m_aTextureAlphas[1] = 0;
    m_aTextureAlphas[2] = 0;
    m_aTextureAlphas[3] = 0;
    m_fFadeStart = 0.0f;
    m_fFadeEnd = 0.0f;
    m_fFadeRangeInv = 1.0f;
    return TTRUE;
}

TFLOAT TCameraObject::GetProjectionCentreX()
{
    return m_fCentreX;
}

TFLOAT TCameraObject::GetProjectionCentreY()
{
    return m_fCentreY;
}

TTransformObject &TCameraObject::GetTransformObject()
{
    return m_TransformObject;
}

TManagedModel::TManagedModel()
{
    m_pModel = TNULL;
}

TBOOL TManagedModel::SetModel(TModel *a_pModel)
{
    m_pModel = a_pModel;
    return TTRUE;
}

void TManagedModel::Destroy()
{
    if (m_pModel) {
        m_pModel->Delete();
        m_pModel = TNULL;
    }
}

TBOOL TManagedModel::Create(const TCHAR *a_szFileName)
{
    TINT iLength = TStringManager::String8Length(a_szFileName);

    if (a_szFileName[iLength - 3] == 't' && a_szFileName[iLength - 2] == 'r' &&
        (a_szFileName[iLength - 1] == 'b' || a_szFileName[iLength - 1] == 'z'))
        return CreateFromTRB(a_szFileName);

    m_pModel = TRenderInterface::GetSingleton()->CreateModel(a_szFileName, 1);
    if (m_pModel == TNULL)
        return TFALSE;
    return TTRUE;
}

TBOOL TManagedModel::CreateFromTRB(const TCHAR *a_szFileName)
{
    m_pModel = TRenderInterface::GetSingleton()->CreateModelTRB(a_szFileName, 1);
    if (m_pModel == TNULL)
        return TFALSE;
    return TTRUE;
}
