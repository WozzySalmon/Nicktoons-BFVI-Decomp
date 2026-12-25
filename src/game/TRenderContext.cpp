// Unit 0x7F17DBBC-0x7F17E67C: TRenderContext, as in Nicktoons Unite! and
// OpenBarnyard.
#include <new>
#define TOSHI_TRENDERCONTEXT_CPP
#include "toshi/TRenderContext.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderName.h"

static inline TFLOAT DegToRad(TFLOAT a_fDeg)
{
    return a_fDeg * ((1.0f / 180.0f) * 3.1415927f);
}

TRenderContext::TRenderContext(TRenderInterface *a_pRenderer)
    : m_pRenderer(a_pRenderer), m_eFlags(FLAG_DIRTY), m_uiClipFlags(0x3F), m_iGuardClipFlags(0), m_eCameraMode(0),
      m_pCurrentSkeletonInstance(TNULL), m_AmbientColor(1.0f, 1.0f, 1.0f, 0.0f), m_FogColor(1.0f, 1.0f, 1.0f, 0.0f),
      m_vFade(1.0f, 1.0f, 1.0f, 1.0f), m_vLighting1(0.5f, 0.5f, 0.5f, 0.0f), m_vLighting2(1.0f, 1.0f, 1.0f),
      m_vLighting3(0.6f, 0.4f), m_fFogDistanceStart(10.0f), m_fFogDistanceEnd(1000.0f), m_fAlphaBlend(1.0f),
      m_fDistanceFade(1.0f), m_fShadeCoefficient(0.0f), m_bUnused3BC(TFALSE), m_pCamera(TNULL)
{
    VIEWPORTPARAMS &rParams = m_oParams;
    // The original sets all of the viewport in each branch.
    if (a_pRenderer->GetCurrentDevice() != TNULL) {
        TFLOAT fWidth = (TFLOAT)a_pRenderer->GetCurrentDevice()->GetMode()->GetWidth();
        TFLOAT fHeight = (TFLOAT)a_pRenderer->GetCurrentDevice()->GetMode()->GetHeight();
        rParams.fX = 0.0f;
        rParams.fY = 0.0f;
        rParams.fWidth = fWidth;
        rParams.fHeight = fHeight;
        rParams.fMinZ = 0.0f;
        rParams.fMaxZ = 1.0f;
    } else {
        rParams.fX = 0.0f;
        rParams.fY = 0.0f;
        rParams.fWidth = 640.0f;
        rParams.fHeight = 480.0f;
        rParams.fMinZ = 0.0f;
        rParams.fMaxZ = 1.0f;
    }

    m_ProjParams.SetFromFOV(m_oParams.fWidth, m_oParams.fHeight, DegToRad(90.0f), 1.0f, 1000.0f);

    m_oModelViewMatrix.Identity();
    m_oWorldViewMatrix.Identity();
    m_eFlags |= FLAG_DIRTY_VIEWMODELMATRIX | FLAG_DIRTY_WORLDMODELMATRIX;

    m_AmbientColor.Set(0.0f, 0.0f, 0.0f, 0.0f);
    ResetColour();
}

TRenderContext::~TRenderContext()
{
}

void TRenderContext::SetModelViewMatrix(const TMatrix44 &a_rMatrix)
{
    m_eFlags |= FLAG_DIRTY_WORLDMODELMATRIX | FLAG_DIRTY_VIEWMODELMATRIX;
    m_oModelViewMatrix = a_rMatrix;
    m_eFlags &= ~(FLAG_HAS_MODELWORLDMATRIX | FLAG_UNK4);
}

void TRenderContext::SetWorldViewMatrix(const TMatrix44 &a_rMatrix)
{
    m_eFlags |= FLAG_DIRTY_WORLDMODELMATRIX;
    m_oWorldViewMatrix = a_rMatrix;
    m_eFlags &= ~(FLAG_HAS_MODELWORLDMATRIX | FLAG_HAS_VIEWWORLDMATRIX | FLAG_UNK5 | FLAG_HAS_WORLDPLANES |
                  FLAG_HAS_GUARDWORLDPLANES);
}

const TMatrix44 &TRenderContext::GetViewWorldMatrix()
{
    if (!(m_eFlags & FLAG_HAS_VIEWWORLDMATRIX)) {
        m_oViewWorldMatrix.InvertOrthogonal(m_oWorldViewMatrix);
        m_eFlags |= FLAG_HAS_VIEWWORLDMATRIX;
    }
    return m_oViewWorldMatrix;
}

void TRenderContext::SetViewportParameters(const VIEWPORTPARAMS &a_rParams)
{
    m_oParams = a_rParams;
    SetDirty(TTRUE);
}

void TRenderContext::SetProjectionParams(const PROJECTIONPARAMS &a_rParams)
{
    m_ProjParams = a_rParams;
    SetDirty(TTRUE);
}

void TRenderContext::SetCameraMode(TINT a_eMode)
{
    m_eCameraMode = a_eMode;
    SetDirty(TTRUE);
}

void TRenderContext::SetDirty(TBOOL a_bDirty)
{
    if (a_bDirty) {
        m_eFlags |= FLAG_DIRTY;
        m_eFlags &= ~(FLAG_UNK4 | FLAG_UNK5 | FLAG_HAS_WORLDPLANES | FLAG_HAS_GUARDWORLDPLANES);
    } else {
        m_eFlags &= ~FLAG_DIRTY;
    }
}

TBOOL TRenderContext::IsDirty() const
{
    return m_eFlags & FLAG_DIRTY;
}

const TPlane *TRenderContext::GetWorldPlanes()
{
    if (!(m_eFlags & FLAG_HAS_WORLDPLANES)) {
        const TMatrix44 &rViewWorld = GetViewWorldMatrix();
        // The original compares the pointers signed (cmpw), after the
        // first plane; no index loop form tried gives that.
        const TPlane *pIn = m_aFrustumPlanes;
        TPlane *pOut = m_aWorldPlanes;
        do {
            TMatrix44::TransformPlaneOrthogonal(*pOut, rViewWorld, *pIn);
            pIn++;
            pOut++;
        } while ((TINT)pIn <= (TINT)&m_aFrustumPlanes[NUM_PLANES - 1]);
        m_eFlags |= FLAG_HAS_WORLDPLANES;
    }
    return m_aWorldPlanes;
}

const TPlane *TRenderContext::GetGuardWorldPlanes()
{
    if (!(m_eFlags & FLAG_HAS_GUARDWORLDPLANES)) {
        const TMatrix44 &rViewWorld = GetViewWorldMatrix();
        // The original compares the pointers signed (cmpw), after the
        // first plane; no index loop form tried gives that.
        const TPlane *pIn = m_aGuardPlanes;
        TPlane *pOut = m_aGuardWorldPlanes;
        do {
            TMatrix44::TransformPlaneOrthogonal(*pOut, rViewWorld, *pIn);
            pIn++;
            pOut++;
        } while ((TINT)pIn <= (TINT)&m_aGuardPlanes[NUM_PLANES - 1]);
        m_eFlags |= FLAG_HAS_GUARDWORLDPLANES;
    }
    return m_aGuardWorldPlanes;
}

void TRenderContext::GetWorldPlanes(TPlane *a_pOutPlanes, TINT a_iNumPlanes)
{
    const TPlane *pWorldPlanes = GetWorldPlanes();
    for (TINT i = 0; i < a_iNumPlanes; i++)
        a_pOutPlanes[i] = pWorldPlanes[i];
}

TINT TRenderContext::CullSphereToFrustum(const TSphere &a_rSphere, const TPlane *a_pPlanes, TINT a_iClipFlags,
                                         TINT a_iClipFlagsMask)
{
    TINT iLeftPlanes = a_iClipFlags & a_iClipFlagsMask;
    TINT iPlaneFlag = 1;

    while (iLeftPlanes != 0) {
        if (iLeftPlanes & iPlaneFlag) {
            TFLOAT fDist = ((const TVector4 &)a_rSphere).DotProduct3((const TVector4 &)*a_pPlanes) - a_pPlanes->m_fDistance;
            if (fDist > a_rSphere.m_fRadius)
                return -1;
            if (fDist < -a_rSphere.m_fRadius)
                a_iClipFlags &= ~iPlaneFlag;
            iLeftPlanes &= ~iPlaneFlag;
        }
        iPlaneFlag <<= 1;
        a_pPlanes++;
    }
    return a_iClipFlags;
}

TBOOL TRenderContext::CullSphereToFrustumSimple(const TSphere &a_rSphere, const TPlane *a_pPlanes, TINT a_iUnused)
{
    for (TINT i = 0; i < NUM_PLANES; i++) {
        TFLOAT fDist = ((const TVector4 &)a_rSphere).DotProduct3((const TVector4 &)*a_pPlanes) - a_pPlanes->m_fDistance;
        if (fDist > a_rSphere.m_fRadius)
            return TFALSE;
        a_pPlanes++;
    }
    return TTRUE;
}

TINT TRenderContext::CullAABoxToFrustum(const TVector4 &a_rcCentre, const TVector4 &a_rcHalfExtents, const TPlane *a_pPlanes,
                                 TINT a_iClipFlags, TINT a_iClipFlagsMask)
{
    TINT iLeftPlanes = a_iClipFlags & a_iClipFlagsMask;
    TINT iPlaneFlag = 1;

    while (iLeftPlanes != 0) {
        if (iLeftPlanes & iPlaneFlag) {
            TVector4 vAbsNormal;
            TVector4 vNormal(a_pPlanes->m_Normal.x, a_pPlanes->m_Normal.y, a_pPlanes->m_Normal.z, 1.0f);
            vAbsNormal.Abs4(vNormal);
            TFLOAT fDist = a_rcCentre.DotProduct3(vNormal) - a_pPlanes->m_fDistance;
            TFLOAT fExtent = a_rcHalfExtents.DotProduct3(vAbsNormal);
            if (fDist > fExtent)
                return -1;
            if (fDist < -fExtent)
                a_iClipFlags &= ~iPlaneFlag;
            iLeftPlanes &= ~iPlaneFlag;
        }
        iPlaneFlag <<= 1;
        a_pPlanes++;
    }
    return a_iClipFlags;
}

static inline TBOOL HasFlag(TUINT32 a_eFlags, TUINT32 a_eFlag)
{
    return (a_eFlags & a_eFlag) != 0;
}

const TMatrix44 &TRenderContext::GetViewModelMatrix()
{
    if (HasFlag(m_eFlags, FLAG_DIRTY_VIEWMODELMATRIX)) {
        m_oViewModelMatrix.Invert(m_oModelViewMatrix);
        m_eFlags &= ~FLAG_DIRTY_VIEWMODELMATRIX;
    }
    return m_oViewModelMatrix;
}

void TRenderContext::ResetColour()
{
    m_aColour[3] = 255;
    m_aColour[2] = 255;
    m_aColour[1] = 255;
    m_aColour[0] = 255;
}

void TRenderContext::ComputePerspectiveProjection(TMatrix44 &a_rOut, const VIEWPORTPARAMS &a_rcViewport,
                                                  const PROJECTIONPARAMS &a_rcProjection)
{
    a_rOut.m_f11 = a_rcProjection.m_Proj.x * 2.0f / a_rcViewport.fWidth;
    a_rOut.m_f21 = 0.0f;
    a_rOut.m_f31 = a_rcProjection.m_Centre.x * 2.0f / a_rcViewport.fWidth - 1.0f;
    a_rOut.m_f41 = 0.0f;
    a_rOut.m_f12 = 0.0f;
    a_rOut.m_f22 = -(a_rcProjection.m_Proj.y * 2.0f / a_rcViewport.fHeight);
    a_rOut.m_f32 = 1.0f - a_rcProjection.m_Centre.y * 2.0f / a_rcViewport.fHeight;
    a_rOut.m_f42 = 0.0f;
    a_rOut.m_f13 = 0.0f;
    a_rOut.m_f23 = 0.0f;
    a_rOut.m_f33 = a_rcProjection.m_fFarClip / (a_rcProjection.m_fFarClip - a_rcProjection.m_fNearClip);
    a_rOut.m_f43 = -(a_rcProjection.m_fFarClip * a_rcProjection.m_fNearClip) /
                   (a_rcProjection.m_fFarClip - a_rcProjection.m_fNearClip);
    a_rOut.m_f14 = 0.0f;
    a_rOut.m_f24 = 0.0f;
    a_rOut.m_f34 = 1.0f;
    a_rOut.m_f44 = 0.0f;
}

// Stripped from the retail binary, which only keeps its two constants (an
// orthographic projection?).
TSTRIPPED void TRenderContext_Stripped(TFLOAT *a_pOut)
{
    a_pOut[0] = 0.0f;
    a_pOut[1] = 1.0f;
}
