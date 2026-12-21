// Stub written by tools/gen_class_stubs.py: only the registration of
// class TLightingNode: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TSceneObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "toshi/TVector2.h"

class TModel;

class TRenderContext {
public:
    void SetAmbientColour(const TVector4 &a_rcColour) { m_AmbientColor = a_rcColour; }
    void SetUnk180(const TVector4 &a_rcValue) { m_vUnk180 = a_rcValue; }
    void SetUnk190(const TVector3 &a_rcValue) { m_vUnk190 = a_rcValue; }
    void SetUnk19C(const TVector2 &a_rcValue) { m_vUnk19C = a_rcValue; }

    TUINT8 m_aUnk00[0x150];
    TVector4 m_AmbientColor; // 0x150
    TUINT8 m_aUnk160[0x20];
    TVector4 m_vUnk180;      // 0x180
    TVector3 m_vUnk190;      // 0x190
    TVector2 m_vUnk19C;      // 0x19C
};

class TRenderInterface : public TObject {
public:
    virtual TBOOL CreateDisplay(const void *a_pParams) = 0;
    virtual TBOOL DestroyDisplay() = 0;
    virtual TBOOL Update(TFLOAT a_fDeltaTime) = 0;
    virtual TBOOL BeginScene() = 0;
    virtual TBOOL EndScene() = 0;
    virtual void *GetCurrentDevice() = 0;
    virtual void *GetCurrentDisplayParams() = 0;
    virtual TBOOL Create() = 0;
    virtual TBOOL Destroy() = 0;
    virtual void RenderIndexPrimitive(TINT a_eType, TINT a_iNumVertices, TINT a_iNumPrimitives, TINT a_pIndices,
                                      TINT a_pVertices, TINT a_iVertexStride) = 0;
    virtual void DumpStats() = 0;
    virtual void GetScreenOffset(TVector2 &a_rVec) = 0;
    virtual void SetScreenOffset(const TVector2 &a_rVec) = 0;
    virtual TFLOAT GetScreenAspectRatio() = 0;
    virtual TFLOAT GetPixelAspectRatio() = 0;
    virtual TBOOL SetPixelAspectRatio(TFLOAT a_fPixelAspectRatio) = 0;
    virtual TBOOL IsTextureFormatSupported(TINT a_eTextureFormat) = 0;
    virtual TBOOL Supports32BitTextures() = 0;
    virtual TRenderContext *CreateRenderContext() = 0;
    virtual void *CreateCapture() = 0;
    virtual void DestroyCapture(void *a_pCapture) = 0;
    virtual void SetLightDirectionMatrix(const TMatrix44 &a_rMatrix) = 0;
    virtual void SetLightColourMatrix(const TMatrix44 &a_rMatrix) = 0;
    virtual void ConnectDefaultViewportHandlers(void *a_pViewport) = 0;
    virtual TModel *CreateModel(const TCHAR *a_szName, TINT a_iUnk) = 0;
    virtual TModel *CreateModel2(void *a_pUnk, TINT a_iUnk) = 0;
    virtual TModel *CreateModelTRB(const TCHAR *a_szName, TINT a_iUnk) = 0;
    virtual void OnInitializationFailureDevice() = 0;
    virtual void OnInitializationFailureDisplay() = 0;
    virtual void CreateDebugText() = 0;
    virtual void DestroyDebugText() = 0;
    virtual TBOOL CreateSystemResources() = 0;
    virtual void DestroySystemResources() = 0;

    TRenderContext *GetCurrentContext() __asm__("fn_7F17F1D0");

    static TRenderInterface *GetSingleton() { return ms_pSingleton; }

    static TRenderInterface *ms_pSingleton __asm__("lbl_80136944");

    TUINT8 m_aUnk04[0x9c];
    TMatrix44 m_LightDirection; // 0xa0
    TMatrix44 m_LightColour;    // 0xe0
};

class TLightingNode : public TSceneObject {
    TDECLARE_CLASS();

public:
    virtual ~TLightingNode();

    TLightingNode();

    virtual TBOOL Render(TScene &a_rScene);

    TMatrix44 m_oLightDirection; // 0x30
    TMatrix44 m_oLightColour;    // 0x70
    TVector4 m_vAmbientColour;   // 0xb0
    TVector4 m_vUnkC0;           // 0xc0
    TVector3 m_vUnkD0;           // 0xd0
    TVector2 m_vUnkDC;           // 0xdc
    TUINT8 m_aUnkE4[0xC];        // 0xe4..0xf0
};

TClass *TLightingNode::GetClass() const { return &ms_oClass; }
TObject *TLightingNode::CreateTObject() { return (TObject *)new TLightingNode(); }
TObject *TLightingNode::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TLightingNode(); }
void TLightingNode::InitialiseClass() {}
void TLightingNode::DeinitialiseClass() {}
TClass TLightingNode::ms_oClass("TLightingNode", &TSceneObject::ms_oClass, TLightingNode::CreateTObject, TLightingNode::CreateTObjectInPlace,
                       TLightingNode::InitialiseClass, TLightingNode::DeinitialiseClass, 0x10000,
                       sizeof(TLightingNode), 16);

TLightingNode::TLightingNode()
{
    m_vAmbientColour.Set(0.0f, 0.0f, 0.0f, 1.0f);
    m_vUnkC0.Set(0.5f, 0.5f, 0.5f, 1.0f);
    m_vUnkD0.Set(1.0f, 1.0f, 1.0f);
    m_vUnkDC.Set(0.6f, 0.4f);
}

TLightingNode::~TLightingNode() {}

TBOOL TLightingNode::Render(TScene &a_rScene)
{
    if (m_uiFlags & 2) {
        TRenderInterface *pRenderer = GetRenderer();
        TRenderContext *pContext = GetRenderer()->GetCurrentContext();
        TMatrix44 oOldDirection;
        TMatrix44 oOldColour;
        oOldDirection = pRenderer->m_LightDirection;
        oOldColour = pRenderer->m_LightColour;
        TVector4 vOldAmbient = pContext->m_AmbientColor;
        TVector4 vOld180 = pContext->m_vUnk180;
        TVector3 vOld190 = pContext->m_vUnk190;
        TVector2 vOld19C = pContext->m_vUnk19C;

        pRenderer->SetLightDirectionMatrix(m_oLightDirection);
        pRenderer->SetLightColourMatrix(m_oLightColour);
        pContext->SetAmbientColour(m_vAmbientColour);
        pContext->SetUnk180(m_vUnkC0);
        pContext->SetUnk190(m_vUnkD0);
        pContext->SetUnk19C(m_vUnkDC);

        TBOOL bResult = TSceneObject::Render(a_rScene);

        pRenderer->SetLightDirectionMatrix(oOldDirection);
        pRenderer->SetLightColourMatrix(oOldColour);
        pContext->SetAmbientColour(vOldAmbient);
        pContext->SetUnk180(vOld180);
        pContext->SetUnk190(vOld190);
        pContext->SetUnk19C(vOld19C);
        return bResult;
    }
    return TTRUE;
}
