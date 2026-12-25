// Unit 0x7F184F78-0x7F185760: TRenderGCInterface, the GameCube renderer.
#include <new>
#include "game/TVideoState.h"
#include "toshi/TObject.h"
#include "toshi/TPlane.h"
#include "toshi/TDList.h"
#include "toshi/TEvent.h"
#include "toshi/TMatrix44.h"
#include "toshi/TModelHAL.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderCaptureGC.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TViewport.h"
#include "game/TTextureFactoryHAL.h"
#include "game/GXDraw.h"

// The scene events carry no data the listeners use.
struct TRenderSceneEvent {
    TUINT8 m_aUnk[8];
};

extern void GXDrawDone() __asm__("GXDrawDone");
extern void BeginFrame() __asm__("fn_8004256C");
extern void EndFrame() __asm__("fn_80042684");
extern TINT g_iClearWithCopy;

TClass *TRenderGCInterface::GetClass() const { return &ms_oClass; }
TObject *TRenderGCInterface::CreateTObject() { return (TObject *)new TRenderGCInterface(); }
TObject *TRenderGCInterface::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TRenderGCInterface(); }
void TRenderGCInterface::InitialiseClass() {}
void TRenderGCInterface::DeinitialiseClass() {}
TClass TRenderGCInterface::ms_oClass("TRenderGCInterface", &TRenderInterface::ms_oClass, TRenderGCInterface::CreateTObject, TRenderGCInterface::CreateTObjectInPlace,
                       TRenderGCInterface::InitialiseClass, TRenderGCInterface::DeinitialiseClass, 0x10000,
                       sizeof(TRenderGCInterface), 16);

TRenderGCInterface::TRenderGCInterface()
    : m_pTextureFactory(TNULL)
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
    m_pTextureFactory = new TTextureFactoryHAL();
    return 1;
}

TINT TRenderGCInterface::Destroy()
{
    if (!IsCreated())
        return 1;
    FlushDyingResources();
    DestroySystemResources();
    delete m_pTextureFactory;
    m_pTextureFactory = TNULL;
    DestroyDisplay();
    return TRenderInterface::Destroy();
}

TINT TRenderGCInterface::CreateDisplay(const DisplayParams *a_pParams)
{
    m_oDisplayParams.m_iHeight = g_oVideoState.m_oMode.m_uiXfbHeight;
    m_oDisplayParams.m_iWidth = g_oVideoState.m_oMode.m_uiWidth;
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

void TRenderGCInterface::WaitForEndOfRender()
{
    GXDrawDone();
}

TINT TRenderGCInterface::BeginScene()
{
    if (TRenderInterface::BeginScene() == TTRUE) {
        m_bInScene = TTRUE;
        g_iClearWithCopy = 1;
        TRenderSceneEvent oEvent;
        m_BeginSceneEmitter.Throw(&oEvent);
        BeginFrame();
    }
    return 1;
}

TINT TRenderGCInterface::EndScene()
{
    TRenderSceneEvent oEvent;
    m_EndSceneEmitter.Throw(&oEvent);
    EndFrame();
    m_bInScene = TFALSE;
    TRenderInterface::EndScene();
    return 1;
}

TRenderAdapter::Mode::Device *TRenderGCInterface::GetCurrentDevice() { return TNULL; }

TRenderInterface::DisplayParams *TRenderGCInterface::GetCurrentDisplayParams()
{
    return &m_oDisplayParams;
}

TRenderCapture *TRenderGCInterface::CreateCapture()
{
    return new TRenderCaptureGC;
}

void TRenderGCInterface::DestroyCapture(TRenderCapture *a_pCapture)
{
    a_pCapture->Destroy();
    delete a_pCapture;
}

TRenderContext *TRenderGCInterface::CreateRenderContext()
{
    return new TRenderContextGC(this);
}

void TRenderGCInterface::ConnectDefaultViewportHandlers(void *a_pViewport)
{
    TRenderInterface::ConnectDefaultViewportHandlers(a_pViewport);
}

TModel *TRenderGCInterface::CreateModel(const TCHAR *a_szName, TINT a_iLoadImmediately)
{
    TModelHAL *pModel = new TModelHAL();
    if (pModel && !pModel->Create(a_szName, a_iLoadImmediately)) {
        pModel->Delete();
        return TNULL;
    }
    return pModel;
}

TModel *TRenderGCInterface::CreateModel2(void *a_pTTMD, TINT a_iLoadImmediately)
{
    TModelHAL *pModel = new TModelHAL();
    if (!pModel->Create((TTMD *)a_pTTMD, a_iLoadImmediately)) {
        pModel->Delete();
        pModel = TNULL;
    }
    return pModel;
}

TModel *TRenderGCInterface::CreateModelTRB(const TCHAR *a_szName, TINT a_iLoadImmediately)
{
    TModelHAL *pModel = new TModelHAL();
    if (!pModel->CreateTRB(a_szName, a_iLoadImmediately)) {
        pModel->Delete();
        pModel = TNULL;
    }
    return pModel;
}

void TRenderGCInterface::CreateDebugText() {}

void TRenderGCInterface::DestroyDebugText() {}

// The matrix as GX takes it (three rows of four, y and z turned round).
void ConvertMatrixToGX(GXMatrix *a_pOut, const TMatrix44 *a_pMatrix)
{
    a_pOut->m_af[0][0] = a_pMatrix->m_f11;
    a_pOut->m_af[0][1] = a_pMatrix->m_f21;
    a_pOut->m_af[0][2] = a_pMatrix->m_f31;
    a_pOut->m_af[0][3] = a_pMatrix->m_f41;
    a_pOut->m_af[1][0] = -a_pMatrix->m_f12;
    a_pOut->m_af[1][1] = -a_pMatrix->m_f22;
    a_pOut->m_af[1][2] = -a_pMatrix->m_f32;
    a_pOut->m_af[1][3] = -a_pMatrix->m_f42;
    a_pOut->m_af[2][0] = -a_pMatrix->m_f13;
    a_pOut->m_af[2][1] = -a_pMatrix->m_f23;
    a_pOut->m_af[2][2] = -a_pMatrix->m_f33;
    a_pOut->m_af[2][3] = -a_pMatrix->m_f43;
}

void TRenderGCInterface::FlushOrderTables()
{
    TGenericDList::TNode *pNode = m_oOrderTables.Begin();
    TGenericDList::TNode *pEnd = m_oOrderTables.End();
    for (; pNode != pEnd; pNode = pNode->Next())
        static_cast<TOrderTable *>(pNode)->Flush();
}
