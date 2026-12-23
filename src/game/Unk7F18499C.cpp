// Registers class TRenderGCInterface.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TPlane.h"
#include "toshi/TDList.h"
#include "toshi/TEvent.h"
#include "toshi/TMatrix44.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderInterface.h"

struct TRenderGCMode {
    TRenderGCMode() : m_ui00(640), m_ui04(480), m_ui08(32), m_ui0C(0), m_ui10(1) {}

    TUINT32 m_ui00;
    TUINT32 m_ui04;
    TUINT32 m_ui08;
    TUINT32 m_ui0C;
    TUINT32 m_ui10;
};

class TUnk7F1869B0 {
public:
    TUnk7F1869B0() __asm__("fn_7F1869B0");
    ~TUnk7F1869B0();

    TUINT8 m_aUnk[0xC];
};

class TRenderGCInterface : public TRenderInterface {
    TDECLARE_CLASS();

public:
    TRenderGCInterface();
    virtual ~TRenderGCInterface();

    virtual TINT CreateDisplay(const DisplayParams *a_pParams);
    virtual TINT DestroyDisplay();
    virtual TINT Update(TFLOAT a_fDeltaTime);
    virtual TINT BeginScene();
    virtual TINT EndScene();
    virtual TRenderDevice *GetCurrentDevice();
    virtual TRenderDisplayMode *GetCurrentDisplayParams();
    virtual TINT Create();
    virtual TINT Destroy();
    virtual TRenderContext *CreateRenderContext();
    virtual void *CreateCapture();
    virtual void DestroyCapture(void *a_pCapture);
    virtual void ConnectDefaultViewportHandlers(void *a_pViewport);
    virtual TModel *CreateModel(const TCHAR *a_szName, TINT a_iUnk) __asm__("fn_7F1853F8");
    virtual TModel *CreateModel2(void *a_pUnk, TINT a_iUnk);
    virtual TModel *CreateModelTRB(const TCHAR *a_szName, TINT a_iUnk);
    virtual void CreateDebugText();
    virtual void DestroyDebugText();
    void Unk7F18522C();
    void Unk7F185628();

    TRenderGCMode m_oMode690;     // 0x690
    TUnk7F1869B0 *m_pUnk6A4;      // 0x6A4
    TGenericDList m_oOrderTables; // 0x6A8
};

class TUnk7F2B3F60 : public TRenderContext {
public:
    TUnk7F2B3F60(TRenderInterface *a_pRenderer);
    virtual ~TUnk7F2B3F60();
    virtual void Update();
    void Unk7F184A74() __asm__("fn_7F184A74");
    void Unk7F184BD8();
    void Unk7F184D64() __asm__("fn_7F184D64");
    void Unk7F184E44() __asm__("fn_7F184E44");
    void Unk7F184F34();

    TUINT8 m_aUnk3CC[4];
    TMatrix44 m_oProjection; // 0x3D0
};

class TUnk7F2BD170 {
public:
    TUnk7F2BD170() __asm__("fn_7F192AB8");

    TUINT8 m_aUnk[0x1c];
};

// What CreateCapture() makes, as DestroyCapture() uses it.
class TUnk7F185330 {
public:
    virtual ~TUnk7F185330();
    virtual void Unk2();
    virtual void Unk3();
};

// A model being created (0xF0 bytes, the vtable pointer at 0xE0).
class TUnk7F192660Base {
public:
    TUINT8 m_aUnk00[0xE0];
    virtual TBOOL Unk1(const TCHAR *a_szName, TINT a_iUnk);
    virtual TBOOL Unk2(void *a_pUnk, TINT a_iUnk);
    virtual void Unk3();
};

class TUnk7F192660 : public TUnk7F192660Base {
public:
    TUnk7F192660() __asm__("fn_7F192660");

    TBOOL Unk7F1927B4(void *a_pTRB, TINT a_iUnk) __asm__("fn_7F1927B4");

    TUINT8 m_aUnkE4[0xC];
};

// The scene events carry no data the listeners use.
struct TUnk7F18524CEvent {
    TUINT8 m_aUnk[8];
};

struct TDisplayConfig {
    TUINT8 m_aUnk00[0x18];
    TUINT16 m_uUnk18;
    TUINT8 m_aUnk1A[2];
    TUINT16 m_uUnk1C;
    TUINT8 m_aUnk1E[6];
};

extern TDisplayConfig lbl_800AD4F0 __asm__("lbl_800AD4F0");
extern void fn_8003B4AC() __asm__("fn_8003B4AC");
extern void fn_8003E9DC(const TMatrix44 &a_rcMatrix, TINT a_eType) __asm__("fn_8003E9DC");
extern void fn_8004256C() __asm__("fn_8004256C");
extern void fn_80042684() __asm__("fn_80042684");
extern TINT lbl_80135750 __asm__("lbl_80135750");

TUnk7F2B3F60::TUnk7F2B3F60(TRenderInterface *a_pRenderer)
    : TRenderContext(a_pRenderer)
{
}

TUnk7F2B3F60::~TUnk7F2B3F60() {}

void TUnk7F2B3F60::Update()
{
    if (IsDirty() == TTRUE) {
        if (m_eCameraMode == 0) {
            Unk7F184A74();
            Unk7F184BD8();
        } else {
            Unk7F184D64();
            Unk7F184E44();
        }
    }
    Unk7F184F34();
}

void TUnk7F2B3F60::Unk7F184BD8()
{
    const PROJECTIONPARAMS &rProjParams = m_ProjParams;
    const VIEWPORTPARAMS &rViewportParams = m_oParams;
    TFLOAT fVal1 = 1.0f / rProjParams.m_Proj.x;
    TFLOAT fVal2 = 1.0f / rProjParams.m_Proj.y;
    TVector4 vec1(-rProjParams.m_Centre.x * fVal1, -rProjParams.m_Centre.y * fVal2, 1.0f, 0.0f);
    TVector4 vec2((rViewportParams.fWidth - rProjParams.m_Centre.x) * fVal1,
                  -rProjParams.m_Centre.y * fVal2, 1.0f, 0.0f);
    TVector4 vec3(-rProjParams.m_Centre.x * fVal1,
                  (rViewportParams.fHeight - rProjParams.m_Centre.y) * fVal2, 1.0f, 0.0f);
    TVector4 vec4((rViewportParams.fWidth - rProjParams.m_Centre.x) * fVal1,
                  (rViewportParams.fHeight - rProjParams.m_Centre.y) * fVal2, 1.0f, 0.0f);

    m_aFrustumPlanes[0].AsVector4().CrossProduct(vec1, vec3);
    m_aFrustumPlanes[1].AsVector4().CrossProduct(vec4, vec2);
    m_aFrustumPlanes[2].AsVector4().CrossProduct(vec2, vec1);
    m_aFrustumPlanes[3].AsVector4().CrossProduct(vec3, vec4);
    m_aFrustumPlanes[0].m_Normal.Normalize();
    m_aFrustumPlanes[1].m_Normal.Normalize();
    m_aFrustumPlanes[2].m_Normal.Normalize();
    m_aFrustumPlanes[3].m_Normal.Normalize();
    m_aFrustumPlanes[4].AsVector4().Set(0.0f, 0.0f, -1.0f, -rProjParams.m_fNearClip);
    m_aFrustumPlanes[5].AsVector4().Set(0.0f, 0.0f, 1.0f, rProjParams.m_fFarClip);
}

void TUnk7F2B3F60::Unk7F184F34()
{
    if (m_eCameraMode == 0)
        fn_8003E9DC(m_oProjection, 0);
    else
        fn_8003E9DC(m_oProjection, 1);
}

TClass *TRenderGCInterface::GetClass() const { return &ms_oClass; }
TObject *TRenderGCInterface::CreateTObject() { return (TObject *)new TRenderGCInterface(); }
TObject *TRenderGCInterface::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TRenderGCInterface(); }
void TRenderGCInterface::InitialiseClass() {}
void TRenderGCInterface::DeinitialiseClass() {}
TClass TRenderGCInterface::ms_oClass("TRenderGCInterface", &TRenderInterface::ms_oClass, TRenderGCInterface::CreateTObject, TRenderGCInterface::CreateTObjectInPlace,
                       TRenderGCInterface::InitialiseClass, TRenderGCInterface::DeinitialiseClass, 0x10000,
                       sizeof(TRenderGCInterface), 16);

TRenderGCInterface::TRenderGCInterface()
    : m_pUnk6A4(TNULL)
{
}

TRenderGCInterface::~TRenderGCInterface()
{
    TRenderGCInterface::Destroy();
}

TINT TRenderGCInterface::Create()
{
    if (!TRenderInterface::Create())
        return 0;
    m_pUnk6A4 = new TUnk7F1869B0();
    return 1;
}

TINT TRenderGCInterface::Destroy()
{
    if (!IsCreated())
        return 1;
    FlushDyingResources();
    DestroySystemResources();
    delete m_pUnk6A4;
    m_pUnk6A4 = TNULL;
    DestroyDisplay();
    return TRenderInterface::Destroy();
}

TINT TRenderGCInterface::CreateDisplay(const DisplayParams *a_pParams)
{
    m_oMode690.m_ui04 = lbl_800AD4F0.m_uUnk1C;
    m_oMode690.m_ui00 = lbl_800AD4F0.m_uUnk18;
    m_bDisplayCreated = TTRUE;
    return 1;
}

TINT TRenderGCInterface::DestroyDisplay()
{
    if (!IsDisplayCreated())
        return 1;
    return TRenderInterface::DestroyDisplay();
}

TINT TRenderGCInterface::Update(TFLOAT a_fDeltaTime)
{
    TRenderInterface::Update(a_fDeltaTime);
    return 1;
}

void TRenderGCInterface::Unk7F18522C()
{
    fn_8003B4AC();
}

TINT TRenderGCInterface::BeginScene()
{
    if (TRenderInterface::BeginScene() == TTRUE) {
        m_bInScene = TTRUE;
        lbl_80135750 = 1;
        TUnk7F18524CEvent oEvent;
        m_BeginSceneEmitter.Throw(&oEvent);
        fn_8004256C();
    }
    return 1;
}

TINT TRenderGCInterface::EndScene()
{
    TUnk7F18524CEvent oEvent;
    m_EndSceneEmitter.Throw(&oEvent);
    fn_80042684();
    m_bInScene = TFALSE;
    TRenderInterface::EndScene();
    return 1;
}

TRenderDevice *TRenderGCInterface::GetCurrentDevice() { return TNULL; }

TRenderDisplayMode *TRenderGCInterface::GetCurrentDisplayParams()
{
    return (TRenderDisplayMode *)&m_oMode690;
}

void *TRenderGCInterface::CreateCapture()
{
    return new TUnk7F2BD170;
}

void TRenderGCInterface::DestroyCapture(void *a_pCapture)
{
    TUnk7F185330 *pCapture = (TUnk7F185330 *)a_pCapture;
    pCapture->Unk3();
    delete pCapture;
}

TRenderContext *TRenderGCInterface::CreateRenderContext()
{
    return new TUnk7F2B3F60(this);
}

void TRenderGCInterface::ConnectDefaultViewportHandlers(void *a_pViewport)
{
    TRenderInterface::ConnectDefaultViewportHandlers(a_pViewport);
}

TModel *TRenderGCInterface::CreateModel2(void *a_pUnk, TINT a_iUnk)
{
    TUnk7F192660 *pModel = new TUnk7F192660();
    if (!pModel->Unk2(a_pUnk, a_iUnk)) {
        pModel->Unk3();
        pModel = TNULL;
    }
    return (TModel *)pModel;
}

TModel *TRenderGCInterface::CreateModelTRB(const TCHAR *a_szName, TINT a_iUnk)
{
    TUnk7F192660 *pModel = new TUnk7F192660();
    if (!pModel->Unk7F1927B4((void *)a_szName, a_iUnk)) {
        pModel->Unk3();
        pModel = TNULL;
    }
    return (TModel *)pModel;
}

void TRenderGCInterface::CreateDebugText() {}

void TRenderGCInterface::DestroyDebugText() {}

void TRenderGCInterface::Unk7F185628()
{
    TGenericDList::TNode *pNode = m_oOrderTables.Begin();
    TGenericDList::TNode *pEnd = m_oOrderTables.End();
    for (; pNode != pEnd; pNode = pNode->Next())
        static_cast<TOrderTable *>(pNode)->Flush();
}
