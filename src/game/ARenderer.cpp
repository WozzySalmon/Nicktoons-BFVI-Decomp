// The game's renderer (OpenToshi's ARenderer; Unite's game/ARenderer.cpp).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AApplication.h"
#include "game/ASkinShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/ASpriteShaderHAL.h"
#include "game/ASysShaderHAL.h"
#include "game/ACamera.h"
#include "game/AGameState.h"
#include "game/AMaterialManager.h"
#include "game/AModelInstance.h"
#include "game/AMoviePlayer.h"
#include "game/ARenderer.h"
#include "game/PoolBlocks.h"
#include "game/AInstanceRenderer.h"
#include "game/ASky.h"
#include "game/AEntityFactory.h"
#include "toshi/T2GUIRectangle.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/AMenuVortex.h"
#include "game/ATerrainInterface.h"
#include "toshi/T2GUI.h"
#include "game/AGameStateController.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AModelFactory.h"
#include "toshi/TOrderTable.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TGCBuffer.h"

extern "C" TFLOAT __ieee754_acosf(TFLOAT a_fValue); // acosf

// In game/AModelLoaderFile.cpp: they do nothing.
extern "C" void fn_7F024474();
extern "C" void fn_7F024478();
void AShadow_DrawAll() __asm__("DrawAll__7AShadow");

extern TINT g_iNumModelsDrawn;            // the models drawn in this frame
extern AModelInstance *g_pDrawLaterModel; // the one to draw later
extern const TFLOAT g_fViewportMaxZ;    // 1.0f
extern const TFLOAT g_fViewportMinZ;    // 0.2f

static const ARenderer::Colour s_oAmbientColour = {0.4f, 0.4f, 0.4f, 1.0f};

ARenderer *TSingleton<ARenderer>::ms_pSingleton = TNULL;
// Not used by the code that is left (OpenToshi has one at this place).
TINT ARenderer::s_iCurrentCamera = 0;

template <class T>
static inline TBOOL IsCreated(T *a_pSingleton)
{
    return a_pSingleton != TNULL;
}

static inline TFLOAT SignOf(TFLOAT a_fValue)
{
    if (a_fValue > 0.0f)
        return 1.0f;
    if (a_fValue < 0.0f)
        return -1.0f;
    return 0.0f;
}

template <class T>
static inline void DestroyShader(T *a_pShader)
{
    a_pShader->Invalidate();
    a_pShader->OnDestroy();
    delete a_pShader;
}

ARenderer::ARenderer()
    : m_iUnused04(0), m_pViewport(TNULL), m_pViewportManager(TNULL), m_pMainViewport(TNULL), m_fFar(140.0f), m_iUnused18(0), m_iUnused1C(0),
      m_iUnused20(0), m_iUnused24(0), m_iUnused30(0), m_oFrameEmitter(this)
{
    m_bRenderGUI = TTRUE;
    m_uiBackgroundColour = 0xFF000000;
    m_bShowViewports = TFALSE;
    m_bIsLoadingScreen = TFALSE;
    m_oAmbientColour = s_oAmbientColour;
    m_iUnused70 = 0;
    m_bSkipFrame = TFALSE;
}

ARenderer::~ARenderer()
{
    TRenderInterface::GetSingleton()->FlushDyingResources();
    TRenderInterface::GetSingleton()->FlushDyingResources();
    TRenderInterface::GetSingleton()->FlushDyingResources();
    TRenderInterface::GetSingleton()->Destroy();
    if (TRenderInterface::GetSingleton() != TNULL)
        delete TRenderInterface::GetSingleton();
}

void ARenderer::Update(TFLOAT a_fDeltaTime)
{
    if (m_bSkipFrame) {
        m_bSkipFrame = TFALSE;
        return;
    }

    TBOOL bRenderWorld = g_oTheApp.m_bRenderWorld;
    TRenderInterface *pRender = TRenderInterface::ms_pSingleton;
    TBOOL bCreated = TTRUE;
    AMoviePlayer *pSingleton = AMoviePlayer::GetSingleton();
    if (pSingleton == TNULL)
        bCreated = TFALSE;
    AMoviePlayer *pPlayer = TNULL;
    if (bCreated)
        pPlayer = pSingleton;
    TBOOL bRenderMovie = TFALSE;
    if (pPlayer && pPlayer->IsMoviePlaying())
        bRenderMovie = TTRUE;

    ThrowFrameEvent();
    TGCBuffer::DestroyBuffers();
    pRender->Update(a_fDeltaTime);
    pRender->BeginScene();

    if (bRenderMovie == TTRUE) {
        if (m_bWorldBehindMovie == TTRUE) {
            GetAppCamera();
            AGUIManager::ms_pSingleton->ShowViewportLines(m_bShowViewports);
            InitialiseViewPort();
            RenderMainScene(a_fDeltaTime, m_pViewportManager->GetCurrentViewport(), m_pViewportManager->GetCurrentCameraObject(), RenderHUD, TFALSE);
            RenderGUI(TFALSE);
        } else {
            RenderMovie(a_fDeltaTime);
            RenderGUI(TFALSE);
        }
    } else if (bRenderWorld == TTRUE) {
        if (m_bShowViewports) {
            TViewport *pViewport = m_pViewportManager->GetCurrentViewport();
            m_pViewportManager->SetMargins(0, 0, 0, 0);
            m_pViewportManager->SetFullScreen(TTRUE);
            pViewport->AllowBackgroundClear(TTRUE);
            pViewport->SetBackgroundColor(0, 0, 0, 0);
            pViewport->Begin();
            pViewport->End();
        }

        GetAppCamera();
        AGUIManager::ms_pSingleton->ShowViewportLines(m_bShowViewports);
        InitialiseViewPort();

        if (AMenuVortex::ms_pSingleton && AMenuVortex::ms_pSingleton->m_bShown) {
            if (AMenuVortex::ms_pSingleton->m_bBehindWorld) {
                RenderMainScene(a_fDeltaTime, m_pViewportManager->GetCurrentViewport(), m_pViewportManager->GetCurrentCameraObject(), RenderHUD, TTRUE);
                RenderMainScene(a_fDeltaTime, m_pViewportManager->GetCurrentViewport(), m_pViewportManager->GetCurrentCameraObject(), MainScene, TFALSE);
                RenderFade(a_fDeltaTime);
                if (g_pDrawLaterModel)
                    RenderMainScene(a_fDeltaTime, m_pViewportManager->GetCurrentViewport(), m_pViewportManager->GetCurrentCameraObject(), RenderFocusModel, TFALSE);
            } else {
                RenderMainScene(a_fDeltaTime, m_pViewportManager->GetCurrentViewport(), m_pViewportManager->GetCurrentCameraObject(), MainScene, TTRUE);
                RenderFade(a_fDeltaTime);
                if (g_pDrawLaterModel)
                    RenderMainScene(a_fDeltaTime, m_pViewportManager->GetCurrentViewport(), m_pViewportManager->GetCurrentCameraObject(), RenderFocusModel, TFALSE);
                RenderMainScene(a_fDeltaTime, m_pViewportManager->GetCurrentViewport(), m_pViewportManager->GetCurrentCameraObject(), RenderHUD, TFALSE);
            }
        } else {
            RenderMainScene(a_fDeltaTime, m_pViewportManager->GetCurrentViewport(), m_pViewportManager->GetCurrentCameraObject(), MainScene, TTRUE);
            RenderFade(a_fDeltaTime);
            if (g_pDrawLaterModel)
                RenderMainScene(a_fDeltaTime, m_pViewportManager->GetCurrentViewport(), m_pViewportManager->GetCurrentCameraObject(), RenderFocusModel, TFALSE);
        }
        RenderGUI(TFALSE);
    } else if (m_bIsLoadingScreen == TTRUE) {
        GetAppCamera();
        AGUIManager::ms_pSingleton->ShowViewportLines(m_bShowViewports);
        InitialiseViewPort();
        RenderLoadingScreen(a_fDeltaTime);
        RenderGUI(TFALSE);
    } else {
        RenderGUI(TFALSE);
    }

    pRender->EndScene();
}

void ARenderer::RenderGUI(TBOOL a_bAllowBackgroundClear)
{
    if (m_bRenderGUI) {
        m_pViewport->AllowBackgroundClear(a_bAllowBackgroundClear);
        m_pViewport->Begin();
        g_pGUI->Render();
        m_pViewport->End();
    }
}

void ARenderer::RenderFade(TFLOAT a_fDeltaTime)
{
    TFLOAT fAlpha = (TFLOAT)(m_pRectangle->m_uiColour & 0xFF) * (1.0f / 255.0f);
    if (g_pDrawLaterModel) {
        fAlpha += a_fDeltaTime * 2.0f;
        if (fAlpha >= 1.0f)
            fAlpha = 1.0f;
    } else {
        fAlpha -= a_fDeltaTime * 2.0f;
        if (fAlpha <= 0.0f)
            fAlpha = 0.0f;
    }
    m_pRectangle->SetAlpha(fAlpha);

    if (fAlpha > 0.0f) {
        m_pViewport->AllowBackgroundClear(TFALSE);
        m_pViewport->Begin();
        g_pGUI->GetRenderer()->BeginScene();
        m_pRectangle->Render();
        g_pGUI->GetRenderer()->EndScene();
        m_pViewport->End();
    }
}

void ARenderer::GetAppCamera()
{
    ACamera *pCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
    TMatrix44 oMatrix = pCamera->m_oMatrix.m_mMatrix;
    oMatrix.Multiply(pCamera->m_oMatrix.m_mShakeMatrix);
    SetCameraObject(oMatrix, pCamera);
}

void ARenderer::InitialiseViewPort()
{
    m_pViewportManager->SetMargins(0, 0, 0, 0);
    m_pViewportManager->SetFullScreen(TTRUE);
    m_pViewportManager->GetCurrentViewport()->SetBackgroundColor((TUINT8)(m_uiBackgroundColour >> 16), (TUINT8)(m_uiBackgroundColour >> 8), (TUINT8)m_uiBackgroundColour, 255);
}

TBOOL ARenderer::CreateInterface()
{
    TOrderTable::CreateStaticData(0x244, 0x7D0);
    return CreateTRender() == TTRUE;
}

TBOOL ARenderer::Create()
{
    (new AWorldShaderHAL)->Create();
    (new ASkinShaderHAL)->Create();
    (new ASysShaderHAL)->Create();
    (new ASpriteShaderHAL)->Create();
    fn_7F024474();

    CreateMainViewport();
    m_pViewportManager = new AXYZViewportManager();
    new AInstanceRenderer();

    TFLOAT fWidth;
    TFLOAT fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    fWidth += 1.0f;
    fHeight += 1.0f;
    m_pRectangle = new T2GUIRectangle();
    m_pRectangle->Create(fWidth, fHeight);
    TFLOAT fAlpha = 0.0f;
    m_pRectangle->SetColour(0xFF);
    m_pRectangle->SetAlpha(fAlpha);
    m_pRectangle->SetVisible(TTRUE);
    return TTRUE;
}

// Two functions the linker dropped: only their constants are left.
static TSTRIPPED TFLOAT ARenderer_StrippedStep(TFLOAT a_fTime)
{
    if (a_fTime > 1.0f / 30.0f)
        return 0.1f;
    return 0.0f;
}

static TSTRIPPED TFLOAT ARenderer_StrippedStep2(TBOOL a_bOn)
{
    return a_bOn ? 0.1f : 0.0f;
}

void ARenderer::Destroy()
{
    if (m_pRectangle)
        delete m_pRectangle;
    if (AInstanceRenderer::ms_pSingleton)
        delete AInstanceRenderer::ms_pSingleton;
    if (m_pViewportManager)
        delete m_pViewportManager;
    m_pViewportManager = TNULL;
    if (m_pViewport)
        delete m_pViewport;
    if (m_pMainViewport)
        delete m_pMainViewport;
    fn_7F024478();
    DestroyShader(ASkinShader::GetSingleton());
    DestroyShader(ASpriteShader::ms_pSingleton);
    DestroyShader(ASysShader::GetSingleton());
    DestroyShader(AWorldShader::GetSingleton());
}

void ARenderer::ThrowFrameEvent()
{
    TINT iData;
    m_oFrameEmitter.Throw(&iData);
}

void ARenderer::RenderLoadingScreen(TFLOAT a_fDeltaTime)
{
    TRenderInterface *pRender = TRenderInterface::ms_pSingleton;
    TViewport *pViewport = m_pViewportManager->GetCurrentViewport();
    TCameraObject *pCameraObject = m_pViewportManager->GetCurrentCameraObject();
    TMatrixStack *pStack = &pRender->m_oMatrixStack;

    TRenderContext *pOldContext = pRender->GetCurrentContext();
    pRender->SetCurrentContext(pViewport->m_pRenderCtx);
    pStack->Reset();
    pStack->Top().Identity();

    pViewport->AllowBackgroundClear(TTRUE);
    pViewport->Begin();
    pCameraObject->Render();
    pStack->Push(pViewport->m_pRenderCtx->m_oWorldViewMatrix);
    TCameraObject *pOldCamera = pViewport->m_pRenderCtx->m_pCamera;
    pViewport->m_pRenderCtx->m_pCamera = pCameraObject;

    // The planes of the view, for what is culled with the camera.
    TRenderInterface *pInterface = TRenderInterface::ms_pSingleton;
    TRenderContext *pContext = pInterface->GetCurrentContext();
    TPlane aPlanes[6];
    pContext->GetWorldPlanes(aPlanes, 6);
    ACamera *pCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
    pContext->SetModelViewMatrix(pContext->m_oWorldViewMatrix);
    pCamera->SetViewPlanes(aPlanes, 6);

    pContext->SetAmbientColour(*(const TVector4 *)&m_oAmbientColour);

    // One light, from the front above.
    TMatrix44 oLightDirection = TMatrix44::ZERO;
    TMatrix44 oLightColour = TMatrix44::ZERO;
    TVector4 vColour(1.0f, 1.0f, 0.73f, 0.0f);
    TVector4 vDirection(0.47f, -0.74f, 0.47f, 0.0f);
    oLightDirection.SetBasisVector4(BASISVECTOR_RIGHT, vDirection);
    pInterface->SetLightDirectionMatrix(oLightDirection);
    oLightColour.SetBasisVector4(BASISVECTOR_RIGHT, vColour);
    pInterface->SetLightColourMatrix(oLightColour);

    AMaterialManager::ms_pSingleton->m_uiFrame = TKernelInterface::GetSingleton()->m_uiNumFrames;
    AMaterialManager::ms_pSingleton->m_fTime = a_fDeltaTime;
    AGameStateController::ms_pSingleton->GetCurrentState()->OnRender();
    if (AMenuVortex::ms_pSingleton)
        AMenuVortex::ms_pSingleton->Render(14.0f);
    if (IsCreated(AModelFactory::ms_pSingleton))
        AModelFactory::ms_pSingleton->RenderLoadingScreenInstances();

    pViewport->m_pRenderCtx->m_pCamera = pOldCamera;
    pStack->Pop();
    pViewport->End();
    pRender->BeginEndSceneHAL();
    pRender->SetCurrentContext(pOldContext);
}

void ARenderer::MainScene(TFLOAT a_fDeltaTime)
{
    if (g_oTheApp.m_bRenderWorld) {
        g_iNumModelsDrawn = 0;
        if (IsCreated(AEntityFactory::ms_pSingleton))
            AEntityFactory::ms_pSingleton->PreRenderUpdate();
        if (IsCreated(AMaterialManager::ms_pSingleton)) {
            AMaterialManager::ms_pSingleton->SetTime(a_fDeltaTime, TKernelInterface::GetSingleton()->m_uiNumFrames);
        }
        if (IsCreated(AModelFactory::ms_pSingleton)) {
            g_pDrawLaterModel = TNULL;
            AModelFactory::ms_pSingleton->Render();
        }
        AGameStateController::ms_pSingleton->GetCurrentState()->OnRender();
        AShadow_DrawAll();
        if (IsCreated(ATerrainInterface::ms_pSingleton))
            ATerrainInterface::ms_pSingleton->Render();
        if (AInstanceRenderer::ms_pSingleton)
            AInstanceRenderer::ms_pSingleton->Render();
        if (IsCreated(ASky::ms_pSingleton))
            ASky::ms_pSingleton->Render();
        if (IsCreated(TParticleSystem::GetSingleton()))
            TParticleSystem::GetSingleton()->Render();
    } else {
        if (IsCreated(ASky::ms_pSingleton))
            ASky::ms_pSingleton->Render();
    }
}

void ARenderer::RenderFocusModel(TFLOAT a_fDeltaTime)
{
    if (g_oTheApp.m_bRenderWorld)
        g_pDrawLaterModel->CullAndRender(g_pDrawLaterModel->m_pSceneObject);
}

void ARenderer::RenderHUD(TFLOAT a_fDeltaTime)
{
    AMenuVortex::ms_pSingleton->Render(14.0f);
}

void ARenderer::RenderMainScene(TFLOAT a_fDeltaTime, TViewport *a_pViewport, TCameraObject *a_pCameraObject,
                                MainSceneCallback a_fnMainScene, TBOOL a_bAllowBackgroundClear)
{
    a_pViewport->AllowDepthClear(TTRUE);

    TRenderInterface *pRender = TRenderInterface::ms_pSingleton;
    TRenderContext *pOldContext = pRender->GetCurrentContext();
    TMatrixStack *pStack = &pRender->m_oMatrixStack;
    pRender->SetCurrentContext(a_pViewport->m_pRenderCtx);
    pStack->Reset();
    pStack->Top().Identity();

    a_pViewport->AllowBackgroundClear(a_bAllowBackgroundClear);
    a_pViewport->Begin();
    a_pCameraObject->Render();
    pStack->Push(a_pViewport->m_pRenderCtx->m_oWorldViewMatrix);
    TCameraObject *pOldCamera = a_pViewport->m_pRenderCtx->m_pCamera;
    a_pViewport->m_pRenderCtx->m_pCamera = a_pCameraObject;

    // The planes of the view, for what is culled with the camera.
    TRenderInterface *pInterface = TRenderInterface::ms_pSingleton;
    TRenderContext *pContext = pInterface->GetCurrentContext();
    TPlane aPlanes[6];
    pContext->GetWorldPlanes(aPlanes, 6);
    ACamera *pCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
    pContext->SetModelViewMatrix(pContext->m_oWorldViewMatrix);
    pCamera->SetViewPlanes(aPlanes, 6);

    pContext->SetAmbientColour(*(const TVector4 *)&m_oAmbientColour);

    // One light, from the front above.
    TMatrix44 oLightDirection = TMatrix44::ZERO;
    TMatrix44 oLightColour = TMatrix44::ZERO;
    TVector4 vColour(1.0f, 1.0f, 0.73f, 0.0f);
    TVector4 vDirection(0.47f, -0.74f, 0.47f, 0.0f);
    oLightDirection.SetBasisVector4(BASISVECTOR_RIGHT, vDirection);
    pInterface->SetLightDirectionMatrix(oLightDirection);
    oLightColour.SetBasisVector4(BASISVECTOR_RIGHT, vColour);
    pInterface->SetLightColourMatrix(oLightColour);

    a_fnMainScene(a_fDeltaTime);

    a_pViewport->m_pRenderCtx->m_pCamera = pOldCamera;
    pStack->Pop();
    a_pViewport->End();
    pRender->BeginEndSceneHAL();
    pRender->SetCurrentContext(pOldContext);
}

void ARenderer::RenderMovie(TFLOAT a_fDeltaTime)
{
    TBOOL bCreated = TTRUE;
    AMoviePlayer *pSingleton = AMoviePlayer::GetSingleton();
    if (pSingleton == TNULL)
        bCreated = TFALSE;
    AMoviePlayer *pPlayer = TNULL;
    if (bCreated)
        pPlayer = pSingleton;
    if (pPlayer)
        pPlayer->Render(a_fDeltaTime);
}

void ARenderer::SetCameraObject(const TMatrix44 &a_rcMatrix, const ACamera *a_pCamera)
{
    TCameraObject *pCameraObject = m_pViewportManager->GetCurrentCameraObject();
    pCameraObject->SetProjectionCentreX(a_pCamera->m_oMatrix.m_fProjectionCentreX);
    pCameraObject->SetProjectionCentreY(a_pCamera->m_oMatrix.m_fProjectionCentreY);
    pCameraObject->SetFOV(a_pCamera->m_oMatrix.m_fFOV);
    pCameraObject->GetTransformObject().SetMatrix(a_rcMatrix);
    pCameraObject->SetFar(m_fFar);
    pCameraObject->SetNear(a_pCamera->m_oMatrix.m_fNear);
}

// Three more dropped functions' constants. The third gave the screen position
// of a point seen from the camera object (-100, -100 when it was too near).
static TSTRIPPED TFLOAT ARenderer_StrippedZero() { return 0.0f; }
static TSTRIPPED TFLOAT ARenderer_StrippedZero2() { return 0.0f; }
static TSTRIPPED TFLOAT ARenderer_StrippedProject(TFLOAT a_fZ, TFLOAT a_fNear)
{
    if (a_fZ < a_fNear)
        return -100.0f;
    return 1.0f / a_fZ;
}

TBOOL ARenderer::ProjectToScreen(const ACamera *a_pCamera, const TVector4 &a_rcPosition, TVector2 &a_rvScreen)
{
    TCameraObject *pCameraObject = m_pViewportManager->GetCurrentCameraObject();
    TRenderContext *pOldContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pViewport->m_pRenderCtx);
    pCameraObject->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOldContext);

    const TRenderContext::PROJECTIONPARAMS &rcProjection = GetCurrentViewport()->m_pRenderCtx->GetProjectionParams();
    TMatrix44 oView = a_pCamera->GetMatrix();
    oView.InvertOrthogonal();
    TVector3 vView;
    TMatrix44::TransformVector(vView, oView, a_rcPosition.AsVector3());
    TFLOAT fInverseZ = 1.0f / vView.z;
    a_rvScreen.x = rcProjection.m_Proj.x * (vView.x * fInverseZ) + rcProjection.m_Centre.x;
    a_rvScreen.y = rcProjection.m_Proj.y * (vView.y * fInverseZ) + rcProjection.m_Centre.y;
    if (vView.z < rcProjection.m_fNearClip || vView.z > rcProjection.m_fFarClip)
        return TFALSE;
    return TTRUE;
}

// Another dropped one: whether the function below gives 0 without margins.
static TSTRIPPED TFLOAT ARenderer_StrippedZero3() { return 0.0f; }

// The side codes: 1/2 off the left/right edge, 3/4 off the top/bottom, 5-8
// the corners (top left, top right, bottom left, bottom right).
TINT ARenderer::ConvertWorldToScreenClipped(const TVector4 &a_rcPosition, TVector2 &a_rvScreen, TFLOAT a_fLeft,
                                            TFLOAT a_fRight, TFLOAT a_fTop, TFLOAT a_fBottom)
{
    TCameraObject *pCameraObject = m_pViewportManager->GetCurrentCameraObject();
    TRenderContext *pOld = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pViewport->m_pRenderCtx);
    pCameraObject->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOld);
    const TRenderContext::VIEWPORTPARAMS &rParams = m_pViewport->m_pRenderCtx->GetViewportParams();
    TFLOAT fWidth = rParams.fWidth;
    TFLOAT fHeight = rParams.fHeight;

    TVector4 vCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_TRANSLATION);
    TVector4 vForward = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.w = 1.0f;
    TVector4 vDown = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
    vDown.Negate3();
    vDown.w = 1.0f;
    TVector4 vDelta;
    vDelta.Substract(a_rcPosition, vCamera);
    vDelta.Normalise();
    if (vDelta.AsVector3().MagnitudeSq() < 0.1f * 0.1f) {
        a_rvScreen.y = a_rvScreen.x = -1.0f;
        return REGION_AtCamera;
    }

    TBOOL bInX;
    TBOOL bInY;
    TBOOL bLeft = TFALSE;
    TBOOL bTop = TFALSE;
    TFLOAT fHalfFOV = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fHalfFOVY = fHalfFOV * fHeight / fWidth;
    TFLOAT fHalfWidth = fWidth * 0.5f;
    TFLOAT fHalfHeight = fHeight * 0.5f;
    TFLOAT fMaxLeft = fHalfFOV * (fHalfWidth - a_fLeft) / fHalfWidth;
    TFLOAT fMaxRight = fHalfFOV * (fHalfWidth - a_fRight) / fHalfWidth;
    TFLOAT fMaxTop = fHalfFOVY * (fHalfHeight - a_fTop) / fHalfHeight;
    TFLOAT fMaxBottom = fHalfFOVY * (fHalfHeight - a_fBottom) / fHalfHeight;
    TFLOAT fUp = TVector4::DotProduct3(vDown, vDelta);
    TVector4 vFlat = vDelta - vDown * fUp;
    if (vFlat.MagnitudeSq() < 0.0001f) {
        a_rvScreen.x = fHalfWidth;
        bInX = TFALSE;
        bInY = TFALSE;
        if (fUp > 0.0f)
            a_rvScreen.y = a_fTop;
        else
            a_rvScreen.y = fHeight - a_fBottom;
    } else {
        vFlat.Normalise();
        TFLOAT fCos = TVector4::DotProduct3(vFlat, vForward);
        TMath::Clip(fCos, -1.0f, 1.0f);
        TVector4 vSide;
        vSide.CrossProduct(vFlat, vForward);
        TFLOAT fSide = vSide.DotProduct3(vDown);
        TFLOAT fAngle = __ieee754_acosf(fCos) * SignOf(fSide);
        if (fAngle >= -fMaxLeft && fAngle <= fMaxRight) {
            bInX = TTRUE;
            a_rvScreen.x = (fWidth * fAngle / fHalfFOV + fWidth) * 0.5f;
        } else if (fAngle < 0.0f) {
            a_rvScreen.x = a_fLeft;
            bInX = TFALSE;
            bLeft = TTRUE;
        } else {
            a_rvScreen.x = fWidth - a_fRight;
            bInX = TFALSE;
        }

        TFLOAT fCosY = TVector4::DotProduct3(vFlat, vDelta);
        TMath::Clip(fCosY, -1.0f, 1.0f);
        TFLOAT fAngleY = __ieee754_acosf(fCosY) * SignOf(-fUp);
        if (fAngleY >= -fMaxTop && fAngleY <= fMaxBottom) {
            bInY = TTRUE;
            a_rvScreen.y = (fHeight * fAngleY / fHalfFOVY + fHeight) * 0.5f;
        } else if (fAngleY < 0.0f) {
            a_rvScreen.y = a_fTop;
            bTop = TTRUE;
            bInY = TFALSE;
        } else {
            a_rvScreen.y = fHeight - a_fBottom;
            bInY = TFALSE;
        }
    }

    if (!bInX && bInY)
        return bLeft ? REGION_Left : REGION_Right;
    if (bInX && !bInY)
        return bTop ? REGION_Top : REGION_Bottom;
    if (!bInX && !bInY) {
        if (bTop)
            return bLeft ? REGION_TopLeft : REGION_TopRight;
        return !bLeft ? REGION_BottomRight : REGION_BottomLeft;
    }
    return 0;
}

void ARenderer::GetScreenRay(ACamera *a_pCamera, const TVector2 &a_rcScreen, TVector3 &a_rvOrigin, TVector3 &a_rvDirection)
{
    TQuaternion oRotation;
    TQuaternion &rRotation = oRotation;
    const TVector3 &rcPosition = a_pCamera->GetMatrix().GetTranslation3();
    TMatrix44::MatToQuat(rRotation, a_pCamera->GetMatrix());
    GetScreenRay(rcPosition, rRotation, a_rcScreen, a_rvOrigin, a_rvDirection);
}

void ARenderer::GetScreenRay(const TVector3 &a_rcPosition, const TQuaternion &a_rcRotation, const TVector2 &a_rcScreen,
                             TVector3 &a_rvOrigin, TVector3 &a_rvDirection)
{
    TCameraObject *pCameraObject = m_pViewportManager->GetCurrentCameraObject();
    TRenderContext *pOldContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pViewport->m_pRenderCtx);
    pCameraObject->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOldContext);

    const TRenderContext::PROJECTIONPARAMS &rcProjection = m_pViewport->m_pRenderCtx->GetProjectionParams();
    TVector3 vRay;
    vRay.x = (a_rcScreen.x - rcProjection.m_Centre.x) / rcProjection.m_Proj.x;
    vRay.y = (a_rcScreen.y - rcProjection.m_Centre.y) / rcProjection.m_Proj.y;
    vRay.z = 1.0f;

    TMatrix44 oMatrix;
    oMatrix.SetFromQuaternion(a_rcRotation);
    oMatrix.GetTranslation3() = a_rcPosition;
    TMatrix44::TransformVector(a_rvDirection, oMatrix, vRay);
    a_rvOrigin = TVector3::VEC_ZERO;
    TMatrix44::TransformVector(a_rvOrigin, oMatrix, a_rvOrigin);
    a_rvDirection -= a_rvOrigin;
    a_rvDirection.Normalize();
}

// A dropped function's constants.
static TSTRIPPED TFLOAT ARenderer_StrippedScale(TBOOL a_bOn)
{
    return a_bOn ? 4.0f : 0.5f;
}

void ARenderer::SetBackgroundColour(TUINT8 a_uiRed, TUINT8 a_uiGreen, TUINT8 a_uiBlue)
{
    if (m_pViewport)
        m_pViewport->SetBackgroundColor(a_uiRed, a_uiGreen, a_uiBlue, 255);
    m_uiBackgroundColour = a_uiRed << 16 | a_uiGreen << 8 | a_uiBlue;
}

void ARenderer::CreateMainViewport()
{
    TRenderInterface::DisplayParams *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    m_pViewport = new TViewport(TTRUE);
    m_pViewport->SetMemBlock(g_apPoolBlocks[0]);
    m_pViewport->SetX(0.0f);
    m_pViewport->SetY(0.0f);
    m_pViewport->SetWidth((TFLOAT)pMode->m_iWidth);
    m_pViewport->SetHeight((TFLOAT)pMode->m_iHeight);
    m_pViewport->SetMinZ(g_fViewportMinZ);
    m_pViewport->SetMaxZ(g_fViewportMaxZ);
    m_pViewport->AllowBackgroundClear(TTRUE);
    m_pViewport->AllowDepthClear(TTRUE);
    m_pViewport->m_bUnused18 = TTRUE;
    m_pViewport->EnableDefaultBeginRender(TTRUE);
    m_pViewport->SetBackgroundColor(0, 0, 0, 255);
}

TViewport *ARenderer::GetCurrentViewport()
{
    return m_pViewportManager->GetCurrentViewport();
}

// The last constant, -1.0f, belongs to a dropped function too.
static TSTRIPPED TFLOAT ARenderer_StrippedMinusOne() { return -1.0f; }
