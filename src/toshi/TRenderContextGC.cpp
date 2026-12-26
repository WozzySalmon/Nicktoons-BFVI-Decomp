// Unit 0x7F18499C-0x7F184F78: the GameCube's render context, as in Nicktoons
// Unite! (there the depth range of the viewport doesn't scale the clip planes).
#include <new>
#include "dolphin/gxenum.h"
#include "toshi/TRenderName.h"
#include "toshi/TPlane.h"
#include "toshi/TVector4.h"
#include "toshi/TViewport.h"

// Nintendo's GX library: GXSetProjection.
void GXSetProjection(const TMatrix44 &a_rcMatrix, TINT a_eType) __asm__("GXSetProjection");

TRenderContextGC::TRenderContextGC(TRenderInterface *a_pRenderer) : TRenderContext(a_pRenderer) {}

TRenderContextGC::~TRenderContextGC() {}

void TRenderContextGC::Update()
{
    if (IsDirty() == 1) {
        if (m_eCameraMode == 0) {
            ComputeOrthographicProjection();
            ComputePerspectiveFrustum();
        } else {
            ComputePerspectiveProjection();
            ComputeOrthographicFrustum();
        }
    }
    ApplyProjection();
}

void TRenderContextGC::ComputeOrthographicProjection()
{
    PROJECTIONPARAMS oProjParams = m_ProjParams;
    const VIEWPORTPARAMS &rViewportParams = m_oParams;
    TFLOAT fNear;
    TFLOAT fFar;
    if (rViewportParams.fMinZ > 0.0f)
        fNear = oProjParams.m_fNearClip * rViewportParams.fMinZ;
    else
        fNear = oProjParams.m_fNearClip;
    if (rViewportParams.fMaxZ > 0.0f)
        fFar = oProjParams.m_fFarClip * rViewportParams.fMaxZ;
    else
        fFar = oProjParams.m_fFarClip;
    TMatrix44 oMatrix;
    oMatrix.m_f11 = oProjParams.m_Proj.x * 2.0f / rViewportParams.fWidth;
    oMatrix.m_f21 = 0.0f;
    oMatrix.m_f31 = oProjParams.m_Centre.x * 2.0f / rViewportParams.fWidth - 1.0f;
    oMatrix.m_f41 = 0.0f;
    oMatrix.m_f12 = 0.0f;
    oMatrix.m_f22 = oProjParams.m_Proj.y * 2.0f / rViewportParams.fHeight;
    oMatrix.m_f32 = oProjParams.m_Centre.y * 2.0f / rViewportParams.fHeight - 1.0f;
    oMatrix.m_f42 = 0.0f;
    oMatrix.m_f13 = 0.0f;
    oMatrix.m_f23 = 0.0f;
    oMatrix.m_f33 = fNear / (fNear - fFar);
    oMatrix.m_f43 = (fNear * fFar) / (fNear - fFar);
    oMatrix.m_f14 = 0.0f;
    oMatrix.m_f24 = 0.0f;
    oMatrix.m_f34 = -1.0f;
    oMatrix.m_f44 = 0.0f;
    m_oProjectionMatrix.Transpose(oMatrix);
}

void TRenderContextGC::ComputePerspectiveFrustum()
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

void TRenderContextGC::ComputePerspectiveProjection()
{
    const PROJECTIONPARAMS &rProjParams = m_ProjParams;
    const VIEWPORTPARAMS &rViewportParams = m_oParams;
    TMatrix44 oMatrix;
    oMatrix.m_f11 = rProjParams.m_Proj.x * 2.0f / rViewportParams.fWidth;
    oMatrix.m_f21 = 0.0f;
    oMatrix.m_f31 = 0.0f;
    oMatrix.m_f41 = rProjParams.m_Centre.x * 2.0f / rViewportParams.fWidth - 1.0f;
    oMatrix.m_f12 = 0.0f;
    oMatrix.m_f22 = rProjParams.m_Proj.y * 2.0f / rViewportParams.fHeight;
    oMatrix.m_f32 = 0.0f;
    oMatrix.m_f42 = 1.0f - rProjParams.m_Centre.y * 2.0f / rViewportParams.fHeight;
    oMatrix.m_f13 = 0.0f;
    oMatrix.m_f23 = 0.0f;
    oMatrix.m_f33 = -1.0f / (rProjParams.m_fFarClip - rProjParams.m_fNearClip);
    oMatrix.m_f43 = -rProjParams.m_fFarClip / (rProjParams.m_fFarClip - rProjParams.m_fNearClip);
    oMatrix.m_f14 = 0.0f;
    oMatrix.m_f24 = 0.0f;
    oMatrix.m_f34 = 0.0f;
    oMatrix.m_f44 = 1.0f;
    m_oProjectionMatrix.Transpose(oMatrix);
}

void TRenderContextGC::ComputeOrthographicFrustum()
{
    const PROJECTIONPARAMS &rProjParams = m_ProjParams;
    const VIEWPORTPARAMS &rViewportParams = m_oParams;
    TFLOAT fWidth = rViewportParams.fWidth;
    TFLOAT fHeight = rViewportParams.fHeight;
    TFLOAT fCentreX = rProjParams.m_Centre.x;
    TFLOAT fCentreY = rProjParams.m_Centre.y;
    TFLOAT fProjXOverOne = 1.0f / rProjParams.m_Proj.x;
    TFLOAT fProjYOverOne = 1.0f / rProjParams.m_Proj.y;
    m_aFrustumPlanes[0].AsVector4().Set(-1.0f, 0.0f, 0.0f, -(-fCentreX * fProjXOverOne));
    m_aFrustumPlanes[1].AsVector4().Set(1.0f, 0.0f, 0.0f, (fWidth - fCentreX) * fProjXOverOne);
    m_aFrustumPlanes[2].AsVector4().Set(0.0f, -1.0f, 0.0f, -(-fCentreY * fProjYOverOne));
    m_aFrustumPlanes[3].AsVector4().Set(0.0f, 1.0f, 0.0f, (fHeight - fCentreY) * fProjYOverOne);
    m_aFrustumPlanes[4].AsVector4().Set(0.0f, 0.0f, -1.0f, -rProjParams.m_fNearClip);
    m_aFrustumPlanes[5].AsVector4().Set(0.0f, 0.0f, 1.0f, rProjParams.m_fFarClip);
}

void TRenderContextGC::ApplyProjection()
{
    if (m_eCameraMode == 0)
        GXSetProjection(m_oProjectionMatrix, GX_PERSPECTIVE);
    else
        GXSetProjection(m_oProjectionMatrix, GX_ORTHOGRAPHIC);
}
