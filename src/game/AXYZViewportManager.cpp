// The viewports of the world (OpenToshi's AXYZViewportManager).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AXYZViewportManager.h"
#include "game/PoolBlocks.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"

extern const TFLOAT g_fViewportMaxZ; // 1.0f
extern const TFLOAT g_fViewportMinZ; // 0.2f

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

AXYZViewportManager::AXYZViewportManager()
{
    m_uiCurrentViewport = VIEWPORT_BottomRight;
    m_iMarginLeft = 0;
    m_iMarginRight = 0;
    m_iMarginTop = 0;
    m_iMarginBottom = 0;

    TRenderInterface::GetSingleton()->GetCurrentDisplayParams();

    TFLOAT fX;
    TFLOAT fY;
    TFLOAT fWidth;
    TFLOAT fHeight;
    GetScreenRect(fX, fY, fWidth, fHeight);

    TFLOAT fHalfWidth = fWidth * 0.5f;
    TFLOAT fHalfHeight = fHeight * 0.5f;
    TFLOAT fMiddleX = fX + fHalfWidth;
    TFLOAT fMiddleY = fY + fHalfHeight;
    m_apViewports[VIEWPORT_TopLeft] = CreateViewport(fX, fY, fHalfWidth, fHalfHeight);
    m_apViewports[VIEWPORT_TopRight] = CreateViewport(fMiddleX, fY, fHalfWidth, fHalfHeight);
    m_apViewports[VIEWPORT_BottomLeft] = CreateViewport(fX, fMiddleY, fHalfWidth, fHalfHeight);
    m_apViewports[VIEWPORT_BottomRight] = CreateViewport(fMiddleX, fMiddleY, fHalfWidth, fHalfHeight);

    for (TINT i = 0; i < VIEWPORT_Count; i++) {
        m_apCameraObjects[i] = new TCameraObject();
        m_apCameraObjects[i]->SetProjectionCentreX(0.5f);
        m_apCameraObjects[i]->SetProjectionCentreY(0.5f);
        m_apCameraObjects[i]->SetFOV(DegToRad(60.0f));
        m_apCameraObjects[i]->GetTransformObject().SetMatrix(TMatrix44::IDENTITY);
        m_apCameraObjects[i]->SetFar(200.0f);
        m_apCameraObjects[i]->SetNear(1.0f);
    }

    // From above, from the side, and from the front twice.
    TMatrix44 oCamera = TMatrix44::IDENTITY;
    TVector4 vTarget(0.0f, -1.0f, 0.0f, 1.0f);
    oCamera.LookAtTarget(TVector4::VEC_ZERO, vTarget);
    oCamera.SetTranslation3(0.0f, -25.0f, 0.0f);
    m_apCameraObjects[VIEWPORT_TopLeft]->GetTransformObject().SetMatrix(oCamera);

    oCamera = TMatrix44::IDENTITY;
    vTarget.Set(1.0f, 0.0f, 0.0f, 1.0f);
    oCamera.LookAtTarget(TVector4::VEC_ZERO, vTarget);
    oCamera.SetTranslation3(25.0f, 0.0f, 0.0f);
    m_apCameraObjects[VIEWPORT_TopRight]->GetTransformObject().SetMatrix(oCamera);

    oCamera = TMatrix44::IDENTITY;
    vTarget.Set(0.0f, 0.0f, 1.0f, 1.0f);
    oCamera.LookAtTarget(TVector4::VEC_ZERO, vTarget);
    oCamera.SetTranslation3(0.0f, 0.0f, 25.0f);
    m_apCameraObjects[VIEWPORT_BottomLeft]->GetTransformObject().SetMatrix(oCamera);

    oCamera = TMatrix44::IDENTITY;
    vTarget.Set(0.0f, 0.0f, 1.0f, 1.0f);
    oCamera.LookAtTarget(TVector4::VEC_ZERO, vTarget);
    oCamera.SetTranslation3(0.0f, 0.0f, 25.0f);
    m_apCameraObjects[VIEWPORT_BottomRight]->GetTransformObject().SetMatrix(oCamera);
}

AXYZViewportManager::~AXYZViewportManager()
{
    for (TINT i = 0; i < VIEWPORT_Count; i++) {
        if (m_apViewports[i])
            delete m_apViewports[i];
    }
    for (TINT j = 0; j < VIEWPORT_Count; j++) {
        if (m_apCameraObjects[j])
            delete m_apCameraObjects[j];
    }
}

TViewport *AXYZViewportManager::CreateViewport(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    TViewport *pViewport = new TViewport(TTRUE);
    pViewport->SetMemBlock(g_apPoolBlocks[0]);
    pViewport->SetX(a_fX);
    pViewport->SetY(a_fY);
    pViewport->SetWidth(a_fWidth);
    pViewport->SetHeight(a_fHeight);
    pViewport->SetMinZ(g_fViewportMinZ);
    pViewport->SetMaxZ(g_fViewportMaxZ);
    pViewport->AllowBackgroundClear(TTRUE);
    pViewport->AllowDepthClear(TTRUE);
    pViewport->m_bUnused18 = TTRUE;
    pViewport->EnableDefaultBeginRender(TTRUE);
    pViewport->SetBackgroundColor(0, 0, 0, 255);
    return pViewport;
}

void AXYZViewportManager::SetFullScreen(TBOOL a_bFullScreen)
{
    TRenderInterface::GetSingleton()->GetCurrentDisplayParams();

    TFLOAT fX;
    TFLOAT fY;
    TFLOAT fWidth;
    TFLOAT fHeight;
    TFLOAT fMiddleX = 0.0f;
    TFLOAT fMiddleY = 0.0f;
    GetScreenRect(fX, fY, fWidth, fHeight);

    if (a_bFullScreen) {
        for (TINT i = 0; i < VIEWPORT_Count; i++) {
            m_apViewports[i]->SetWidth(0.0f);
            m_apViewports[i]->SetHeight(0.0f);
        }
        TViewport *pViewport = GetCurrentViewport();
        pViewport->SetX(fMiddleX);
        pViewport->SetY(fMiddleY);
        pViewport->SetWidth(fWidth);
        pViewport->SetHeight(fHeight);
    } else {
        fWidth *= 0.5f;
        fHeight *= 0.5f;
        fMiddleX = fX + fWidth;
        fMiddleY = fY + fHeight;

        TViewport *pViewport = m_apViewports[VIEWPORT_BottomRight];
        pViewport->SetX(fMiddleX);
        pViewport->SetY(fMiddleY);
        pViewport->SetWidth(fWidth);
        pViewport->SetHeight(fHeight);

        pViewport = m_apViewports[VIEWPORT_TopLeft];
        pViewport->SetX(fX);
        pViewport->SetY(fY);
        pViewport->SetWidth(fWidth);
        pViewport->SetHeight(fHeight);

        pViewport = m_apViewports[VIEWPORT_TopRight];
        pViewport->SetX(fMiddleX);
        pViewport->SetY(fY);
        pViewport->SetWidth(fWidth);
        pViewport->SetHeight(fHeight);

        pViewport = m_apViewports[VIEWPORT_BottomLeft];
        pViewport->SetX(fX);
        pViewport->SetY(fMiddleY);
        pViewport->SetWidth(fWidth);
        pViewport->SetHeight(fHeight);
    }
}

void AXYZViewportManager::GetScreenRect(TFLOAT &a_rfX, TFLOAT &a_rfY, TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    TRenderInterface::DisplayParams *pMode = TRenderInterface::GetSingleton()->GetCurrentDisplayParams();
    a_rfWidth = (TFLOAT)pMode->m_iWidth - (TFLOAT)m_iMarginRight - (TFLOAT)m_iMarginLeft;
    a_rfHeight = (TFLOAT)pMode->m_iHeight - (TFLOAT)m_iMarginBottom - (TFLOAT)m_iMarginTop;
    a_rfX = (TFLOAT)m_iMarginLeft;
    a_rfY = (TFLOAT)m_iMarginTop;
}

// The linker dropped the next two (as they are in OpenToshi); only their
// constants are left.
AXYZViewportManager::VIEWPORT AXYZViewportManager::GetViewportAt(TINT a_iX, TINT a_iY) const
{
    for (TINT i = 0; i < VIEWPORT_Count; i++) {
        TViewport *pViewport = m_apViewports[i];
        if (pViewport->GetX() <= (TFLOAT)a_iX && (TFLOAT)a_iX <= pViewport->GetX() + pViewport->GetWidth() &&
            pViewport->GetY() <= (TFLOAT)a_iY && (TFLOAT)a_iY <= pViewport->GetY() + pViewport->GetHeight())
            return (VIEWPORT)i;
    }
    return VIEWPORT_NONE;
}

void AXYZViewportManager::GetScreenRay(VIEWPORT a_eViewport, TINT a_iX, TINT a_iY, TVector4 &a_rvDirection) const
{
    const TRenderContext::PROJECTIONPARAMS &rcProjection = m_apViewports[a_eViewport]->m_pRenderCtx->GetProjectionParams();
    a_rvDirection.x = ((TFLOAT)a_iX - rcProjection.m_Centre.x) / rcProjection.m_Proj.x;
    a_rvDirection.y = ((TFLOAT)a_iY - rcProjection.m_Centre.y) / rcProjection.m_Proj.y;
    a_rvDirection.z = 1.0f;
    a_rvDirection.w = 1.0f;
}

void AXYZViewportManager::SetMargins(TINT a_iLeft, TINT a_iRight, TINT a_iTop, TINT a_iBottom)
{
    m_iMarginBottom = a_iBottom;
    m_iMarginLeft = a_iLeft;
    m_iMarginRight = a_iRight;
    m_iMarginTop = a_iTop;
}
