// Unit 0x7F082750-0x7F085F78: ACollisionObject, the collision object
// (include/game/ACollisionObject.h), from Nicktoons Unite!'s with turned boxes.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TPlane.h"
#include "toshi/TCollision.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACollisionObject.h"

extern const TFLOAT g_fMaxFloat __asm__("lbl_80136CD0");
extern const TFLOAT g_fEpsilon __asm__("lbl_80136CD4");

// A box's axes, and the directions of its corners.
static const TVector4 s_avAxes[3] = {
    TVector4(1.0f, 0.0f, 0.0f), TVector4(0.0f, 1.0f, 0.0f), TVector4(0.0f, 0.0f, 1.0f)
};
static const TVector4 s_avCorners[8] = {
    TVector4(1.0f, 1.0f, 1.0f),   TVector4(1.0f, 1.0f, -1.0f),   TVector4(-1.0f, 1.0f, -1.0f), TVector4(-1.0f, 1.0f, 1.0f),
    TVector4(-1.0f, -1.0f, 1.0f), TVector4(-1.0f, -1.0f, -1.0f), TVector4(1.0f, -1.0f, -1.0f), TVector4(1.0f, -1.0f, 1.0f)
};

ACollisionObject::ACollisionObject(TObject *a_pOwner, TINT a_iType, TINT a_iFlags)
{
    m_vCenter = TVector4::VEC_ZERO;
    m_vHalfSize = TVector4::VEC_ZERO;
    m_oMatrix = TMatrix44::IDENTITY;
    m_uiFlags80 = FLAG_UNK2 | FLAG_BOUNDS_DIRTY;
    m_pModelInstance = TNULL;
    m_pOwner = a_pOwner;
    m_iGroups = a_iFlags;
    m_iType = a_iType;
    m_fRadius = -1.0f;
}

ACollisionObject::~ACollisionObject()
{
}

TBOOL ACollisionObject::CollideSweptAABB(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                                TFLOAT &a_rfDistance, TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask,
                                ACollisionFunctor *a_pFunctor)
{
    static TFLOAT s_fStraight = 1.0f - g_fEpsilon;

    if (m_pModelInstance != TNULL) {
        return m_pModelInstance->CollideSweptAABB(a_rcCenter, a_rcHalfSize, a_rcDirection, a_rfDistance, a_rvNormal, a_fMaxStep, a_rfStep, a_uiMask,
                                     a_pFunctor);
    }
    if (IsOriented() && (TMath::Abs(m_oMatrix.m_f11) < s_fStraight || TMath::Abs(m_oMatrix.m_f22) < s_fStraight ||
                         TMath::Abs(m_oMatrix.m_f33) < s_fStraight)) {
        TBOOL bResult = SweptAABBVsOBB(a_rcCenter, a_rcHalfSize, a_rcDirection, a_rfDistance, a_rvNormal, m_vCenter, m_oMatrix, m_vHalfSize,
                                      a_pFunctor);
        if (bResult && a_fMaxStep > 0.0f) {
            // Half the box's height: the axis that points up the most.
            TFLOAT fX = TMath::Abs(m_oMatrix.m_f11);
            TFLOAT fY = TMath::Abs(m_oMatrix.m_f22);
            TFLOAT fZ = TMath::Abs(m_oMatrix.m_f33);
            TVector4 vHalfSize = m_vHalfSize;
            m_oMatrix.TransformVector(vHalfSize);
            TFLOAT fHeight;
            if (fX > fY) {
                if (fX > fZ)
                    fHeight = vHalfSize.x;
                else
                    fHeight = vHalfSize.z;
            } else if (fY > fZ) {
                fHeight = vHalfSize.y;
            } else {
                fHeight = vHalfSize.z;
            }
            TFLOAT fTop = m_vCenter.y - TMath::Abs(fHeight);
            TFLOAT fStep = TMath::Abs(a_rcCenter.y + fHeight - fTop);
            if (fStep <= a_fMaxStep)
                a_rfStep = fStep;
            else
                a_rfStep = -1.0f;
        }
        return bResult;
    }
    TBOOL bResult = TCollision::AABBSweptvsAABB(a_rcCenter, a_rcHalfSize, a_rcDirection, m_vCenter, m_vHalfSize, a_rvNormal, a_rfDistance);
    if (bResult && a_fMaxStep > 0.0f) {
        TFLOAT fStep = a_rcCenter.y + a_rcHalfSize.y - (m_vCenter.y - m_vHalfSize.y);
        if (fStep <= a_fMaxStep)
            a_rfStep = fStep;
        else
            a_rfStep = -1.0f;
    }
    return bResult;
}

TBOOL ACollisionObject::CollideRay(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance, TINT a_iUnk)
{
    TBOOL bResult;
    if (m_pModelInstance != TNULL) {
        bResult = m_pModelInstance->CollideRay(a_rcOrigin, a_rcDirection, a_rfDistance, a_iUnk);
    } else if (!IsOriented()) {
        bResult = TMath::RayVsAABB(a_rcOrigin, a_rcDirection, m_vCenter, m_vHalfSize, a_rfDistance);
    } else {
        bResult = RayVsOBB(a_rcOrigin, a_rcDirection, m_vCenter, m_oMatrix, m_vHalfSize, a_rfDistance);
    }
    return bResult;
}

TBOOL ACollisionObject::CollideRay(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                                ACollisionRayHits *a_pHits, TINT a_iUnk)
{
    TBOOL bResult;
    if (m_pModelInstance != TNULL) {
        bResult = m_pModelInstance->CollideRay(a_rcOrigin, a_rcDirection, a_rfDistance, a_pHits, a_iUnk);
        if (bResult && (m_iType == 1 || m_iType == 2))
            a_pHits->Back().m_pOwner = m_pOwner;
    } else if (IsOriented()) {
        bResult = RayVsOBB(a_rcOrigin, a_rcDirection, m_vCenter, m_oMatrix, m_vHalfSize, a_rfDistance);
        if (bResult && (m_iType == 1 || m_iType == 2))
            a_pHits->PushBack()->m_pOwner = m_pOwner;
    } else {
        bResult = TMath::RayVsAABB(a_rcOrigin, a_rcDirection, m_vCenter, m_vHalfSize, a_rfDistance);
        if (bResult && (m_iType == 1 || m_iType == 2))
            a_pHits->PushBack()->m_pOwner = m_pOwner;
    }
    return bResult;
}

// Copies a plane's normal into a_rOut with w 1.0f. Through the reference,
// the 1.0f loads after x and before y and z, as in the original (a direct
// a_pOut->Set(...) loads it last).
static inline void SetNormal(TVector4 &a_rOut, const TVector4 &a_rPlane)
{
    a_rOut.Set(a_rPlane.x, a_rPlane.y, a_rPlane.z, 1.0f);
}

// The sphere at a_rCenter (radius a_fRadius) moving along a_rDirection
// against the box a_rBoxCenter +- a_rBoxHalf: each face is two triangles.
// The nearest hit before *a_pDistance is kept: its distance goes back to
// *a_pDistance and its face normal (w 1.0f) to *a_pOut.
TBOOL ACollisionObject::SweptSphereVsAABB(const TVector4 &a_rCenter, TFLOAT a_fRadius, const TVector4 &a_rDirection, TFLOAT *a_pDistance,
                                TVector4 *a_pOut, const TVector4 &a_rBoxCenter, TVector4 a_rBoxHalf)
{
    TBOOL bHit = TFALSE;
    const TVector4 *apVertices[3];
    TVector4 aCorners[4];
    TVector4 vNormal;
    TPlane oPlane;
    TFLOAT fNearest = *a_pDistance;

    // One triangle of a face: a hit nearer than *a_pDistance is kept.
#define TRIANGLE(A, B, C)                                                                              \
    fDistance = *a_pDistance;                                                                          \
    apVertices[0] = &aCorners[A];                                                                      \
    apVertices[1] = &aCorners[B];                                                                      \
    apVertices[2] = &aCorners[C];                                                                      \
    oPlane.Set(aCorners[A].AsVector3(), aCorners[B].AsVector3(), aCorners[C].AsVector3());     \
    if (TMath::SweptSphereVsTriangle(a_rCenter, a_fRadius, a_rDirection, apVertices, fDistance, oPlane, vNormal) && \
        fDistance <= *a_pDistance) {                                                                \
        fNearest = fDistance;                                                                          \
        bHit = TTRUE;                                                                                  \
        SetNormal(*a_pOut, oPlane.AsVector4());                                                        \
    }

    // +z
    for (TINT i = 0; i < 4; i++)
        aCorners[i] = a_rBoxCenter + TVector4::VEC_POSZ * a_rBoxHalf.z;
    aCorners[0].x -= a_rBoxHalf.x;
    aCorners[0].y -= a_rBoxHalf.y;
    aCorners[1].x += a_rBoxHalf.x;
    aCorners[1].y -= a_rBoxHalf.y;
    aCorners[2].x += a_rBoxHalf.x;
    aCorners[2].y += a_rBoxHalf.y;
    aCorners[3].x -= a_rBoxHalf.x;
    aCorners[3].y += a_rBoxHalf.y;
    TFLOAT fDistance;
    TRIANGLE(0, 1, 2)
    TRIANGLE(2, 3, 0)

    // -z
    for (TINT i = 0; i < 4; i++)
        aCorners[i] -= TVector4::VEC_POSZ * a_rBoxHalf.z * 2.0f;
    TRIANGLE(2, 1, 0)
    TRIANGLE(0, 3, 2)

    // +x
    for (TINT i = 0; i < 4; i++)
        aCorners[i] = a_rBoxCenter + TVector4::VEC_POSX * a_rBoxHalf.x;
    aCorners[0].z -= a_rBoxHalf.z;
    aCorners[0].y -= a_rBoxHalf.y;
    aCorners[1].z += a_rBoxHalf.z;
    aCorners[1].y -= a_rBoxHalf.y;
    aCorners[2].z += a_rBoxHalf.z;
    aCorners[2].y += a_rBoxHalf.y;
    aCorners[3].z -= a_rBoxHalf.z;
    aCorners[3].y += a_rBoxHalf.y;
    TRIANGLE(2, 1, 0)
    TRIANGLE(0, 3, 2)

    // -x
    for (TINT i = 0; i < 4; i++)
        aCorners[i] -= TVector4::VEC_POSX * a_rBoxHalf.x * 2.0f;
    TRIANGLE(0, 1, 2)
    TRIANGLE(2, 3, 0)

    // +y
    for (TINT i = 0; i < 4; i++)
        aCorners[i] = a_rBoxCenter + TVector4::VEC_POSY * a_rBoxHalf.y;
    aCorners[0].x -= a_rBoxHalf.x;
    aCorners[0].z -= a_rBoxHalf.z;
    aCorners[1].x -= a_rBoxHalf.x;
    aCorners[1].z += a_rBoxHalf.z;
    aCorners[2].x += a_rBoxHalf.x;
    aCorners[2].z += a_rBoxHalf.z;
    aCorners[3].x += a_rBoxHalf.x;
    aCorners[3].z -= a_rBoxHalf.z;
    TRIANGLE(0, 1, 2)
    TRIANGLE(2, 3, 0)

    // -y
    for (TINT i = 0; i < 4; i++)
        aCorners[i] -= TVector4::VEC_POSY * a_rBoxHalf.y * 2.0f;
    TRIANGLE(2, 1, 0)
    TRIANGLE(0, 3, 2)
#undef TRIANGLE

    *a_pDistance = fNearest;
    return bHit;
}

TBOOL ACollisionObject::CollideSweptSphere(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection, TFLOAT *a_pfDistance,
                                TVector4 *a_pvNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep, ACollisionFunctor *a_pFunctor, TUINT a_uiMask)
{
    TBOOL bResult;
    if (m_pModelInstance != TNULL) {
        bResult = m_pModelInstance->CollideSweptSphere(a_rcCenter, a_fRadius, a_rcDirection, *a_pfDistance, *a_pvNormal, a_fMaxStep, *a_pfStep, a_uiMask,
                                        a_pFunctor);
    } else if (!IsOriented()) {
        bResult = SweptSphereVsAABB(a_rcCenter, a_fRadius, a_rcDirection, a_pfDistance, a_pvNormal, m_vCenter, m_vHalfSize);
    } else {
        bResult = SweptSphereVsOBB(a_rcCenter, a_fRadius, a_rcDirection, a_pfDistance, a_pvNormal, m_vCenter, m_oMatrix, m_vHalfSize);
    }
    return bResult;
}

TBOOL ACollisionObject::SphereIntersectsAABB(const TVector4 &a_rSphere, const TVector4 &a_rCenter, const TVector4 &a_rHalf)
{
    TVector4 vDelta = a_rSphere - a_rCenter;
    TFLOAT fX = __builtin_fabsf(vDelta.x);
    TFLOAT fY = __builtin_fabsf(vDelta.y);
    TFLOAT fZ = __builtin_fabsf(vDelta.z);
    TFLOAT fDX = fX - a_rHalf.x;
    TFLOAT fDY = fY - a_rHalf.y;
    TFLOAT fDZ = fZ - a_rHalf.z;
    TFLOAT fRadius = a_rSphere.w;
    if (fX <= a_rHalf.x) {
        if (fY <= a_rHalf.y) {
            if (fZ <= a_rHalf.z)
                return TTRUE;
            return fDZ <= fRadius;
        } else {
            if (fZ <= a_rHalf.z)
                return fDY <= fRadius;
            return fDY * fDY + fDZ * fDZ <= fRadius * fRadius;
        }
    } else {
        if (fY <= a_rHalf.y) {
            if (fZ <= a_rHalf.z)
                return fDX <= fRadius;
            return fDX * fDX + fDZ * fDZ <= fRadius * fRadius;
        } else {
            if (fZ <= a_rHalf.z)
                return fDX * fDX + fDY * fDY <= fRadius * fRadius;
            return fDX * fDX + fDY * fDY + fDZ * fDZ <= fRadius * fRadius;
        }
    }
}

TBOOL ACollisionObject::CollideSphere(const TVector4 &a_rcSphere, TFLOAT &a_rfDepth, TVector4 &a_rvNormal, TUINT a_uiMask, ACollisionFunctor *a_pFunctor)
{
    if (m_pModelInstance != TNULL)
        return m_pModelInstance->CollideSphere(a_rcSphere, a_rfDepth, a_rvNormal, a_uiMask, a_pFunctor);
    if (IsOriented()) {
        TVector4 vSphere = a_rcSphere;
        vSphere -= m_vCenter;
        m_oMatrix.RotateVector(vSphere);
        return SphereIntersectsAABB(vSphere, TVector4::VEC_ZERO, m_vHalfSize);
    }
    return SphereIntersectsAABB(a_rcSphere, m_vCenter, m_vHalfSize);
}

void ACollisionObject::CollideBox(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, ACollisionHits *a_pHits, TINT a_iUnk)
{
    if (m_pModelInstance != TNULL) {
        m_pModelInstance->CollideBox(a_rcCenter, a_rcHalfSize, a_pHits, a_iUnk);
    } else if (TCollision::AABBvsAABB(a_rcCenter, a_rcHalfSize, m_vCenter, m_vHalfSize)) {
        ACollisionHits::Item *pItem = &a_pHits->m_aItems[a_pHits->m_iCount++];
        pItem->m_uiType = ACollisionHits::TYPE_Box;
        pItem->m_vCenter = m_vCenter;
        pItem->m_vHalfSize = m_vHalfSize;
    }
}

TBOOL ACollisionObject::CollideAABB(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUINT a_uiMask, ACollisionFunctor *a_pFunctor)
{
    TBOOL bResult;
    if (m_pModelInstance != TNULL) {
        bResult = m_pModelInstance->CollideAABB(a_rcCenter, a_rcHalfSize, a_uiMask, a_pFunctor);
    } else if (!IsOriented()) {
        bResult = TCollision::AABBvsAABB(a_rcCenter, a_rcHalfSize, m_vCenter, m_vHalfSize);
    } else {
        bResult = TCollision::AABBvsOBB(a_rcCenter, a_rcHalfSize, m_vCenter, m_oMatrix, m_vHalfSize);
    }
    return bResult;
}

TBOOL ACollisionObject::RayVsOBB(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, const TVector4 &a_rcCenter,
                                const TMatrix44 &a_rcMatrix, TVector4 a_vHalfSize, TFLOAT &a_rfDistance)
{
    TVector4 vOrigin = a_rcOrigin;
    vOrigin -= a_rcCenter;
    a_rcMatrix.TransformVector(vOrigin);
    TVector4 vDirection = a_rcDirection;
    a_rcMatrix.TransformVector(vDirection);
    return TMath::RayVsAABB(vOrigin, vDirection, TVector4::VEC_ZERO, a_vHalfSize, a_rfDistance);
}

// The same for a turned box: its axes are the matrix's.
TBOOL ACollisionObject::SweptSphereVsOBB(const TVector4 &a_rCenter, TFLOAT a_fRadius, const TVector4 &a_rDirection, TFLOAT *a_pDistance,
                                TVector4 *a_pOut, const TVector4 &a_rBoxCenter, const TMatrix44 &a_rMatrix, const TVector4 &a_rBoxHalf)
{
    TBOOL bHit = TFALSE;
    const TVector4 *apVertices[3];
    TVector4 aCorners[4];
    TVector4 vNormal;
    TPlane oPlane;
    TFLOAT fNearest = *a_pDistance;
    const TVector4 &rAxisX = a_rMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    const TVector4 &rAxisY = a_rMatrix.AsBasisVector4(BASISVECTOR_UP);
    const TVector4 &rAxisZ = a_rMatrix.AsBasisVector4(BASISVECTOR_FORWARD);

    // One triangle of a face: a hit nearer than the nearest so far is kept.
#define TRIANGLE(A, B, C)                                                                              \
    apVertices[0] = &aCorners[A];                                                                      \
    apVertices[1] = &aCorners[B];                                                                      \
    apVertices[2] = &aCorners[C];                                                                      \
    fDistance = fNearest;                                                                              \
    oPlane.Set(aCorners[A].AsVector3(), aCorners[B].AsVector3(), aCorners[C].AsVector3());     \
    if (TMath::SweptSphereVsTriangle(a_rCenter, a_fRadius, a_rDirection, apVertices, fDistance, oPlane, vNormal) && \
        fDistance <= fNearest) {                                                                       \
        fNearest = fDistance;                                                                          \
        bHit = TTRUE;                                                                                  \
        SetNormal(*a_pOut, oPlane.AsVector4());                                                        \
    }

    // +z
    for (TINT i = 0; i < 4; i++)
        aCorners[i] = a_rBoxCenter + rAxisZ * a_rBoxHalf.z;
    aCorners[0] -= rAxisX * a_rBoxHalf.x;
    aCorners[0] -= rAxisY * a_rBoxHalf.y;
    aCorners[1] += rAxisX * a_rBoxHalf.x;
    aCorners[1] -= rAxisY * a_rBoxHalf.y;
    aCorners[2] += rAxisX * a_rBoxHalf.x;
    aCorners[2] += rAxisY * a_rBoxHalf.y;
    aCorners[3] -= rAxisX * a_rBoxHalf.x;
    aCorners[3] += rAxisY * a_rBoxHalf.y;
    TFLOAT fDistance;
    TRIANGLE(0, 1, 2)
    TRIANGLE(2, 3, 0)

    // -z
    for (TINT i = 0; i < 4; i++)
        aCorners[i] -= rAxisZ * a_rBoxHalf.z * 2.0f;
    TRIANGLE(2, 1, 0)
    TRIANGLE(0, 3, 2)

    // +x
    for (TINT i = 0; i < 4; i++)
        aCorners[i] = a_rBoxCenter + rAxisX * a_rBoxHalf.x;
    aCorners[0] -= rAxisZ * a_rBoxHalf.z;
    aCorners[0] -= rAxisY * a_rBoxHalf.y;
    aCorners[1] += rAxisZ * a_rBoxHalf.z;
    aCorners[1] -= rAxisY * a_rBoxHalf.y;
    aCorners[2] += rAxisZ * a_rBoxHalf.z;
    aCorners[2] += rAxisY * a_rBoxHalf.y;
    aCorners[3] -= rAxisZ * a_rBoxHalf.z;
    aCorners[3] += rAxisY * a_rBoxHalf.y;
    TRIANGLE(2, 1, 0)
    TRIANGLE(0, 3, 2)

    // -x
    for (TINT i = 0; i < 4; i++)
        aCorners[i] -= rAxisX * a_rBoxHalf.x * 2.0f;
    TRIANGLE(0, 1, 2)
    TRIANGLE(2, 3, 0)

    // +y
    for (TINT i = 0; i < 4; i++)
        aCorners[i] = a_rBoxCenter + rAxisY * a_rBoxHalf.y;
    aCorners[0] -= rAxisZ * a_rBoxHalf.z;
    aCorners[0] -= rAxisX * a_rBoxHalf.x;
    aCorners[1] += rAxisZ * a_rBoxHalf.z;
    aCorners[1] -= rAxisX * a_rBoxHalf.x;
    aCorners[2] += rAxisZ * a_rBoxHalf.z;
    aCorners[2] += rAxisX * a_rBoxHalf.x;
    aCorners[3] -= rAxisZ * a_rBoxHalf.z;
    aCorners[3] += rAxisX * a_rBoxHalf.x;
    TRIANGLE(0, 1, 2)
    TRIANGLE(2, 3, 0)

    // -y
    for (TINT i = 0; i < 4; i++)
        aCorners[i] -= rAxisY * a_rBoxHalf.y * 2.0f;
    TRIANGLE(2, 1, 0)
    TRIANGLE(0, 3, 2)
#undef TRIANGLE

    *a_pDistance = fNearest;
    return bHit;
}

static inline TVector4 Transform(const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVector)
{
    TVector4 vResult;
    TMatrix44::TransformVector(vResult, a_rcMatrix, a_rcVector);
    return vResult;
}

// A box moving along a_rcDirection against a turned one: the places where the
// two start and stop touching along each of the 15 axes that can part them.
TBOOL ACollisionObject::SweptAABBVsOBB(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                                TFLOAT &a_rfDistance, TVector4 &a_rvNormal, const TVector4 &a_rcBoxCenter, const TMatrix44 &a_rcMatrix,
                                const TVector4 &a_rcBoxHalf, ACollisionFunctor *a_pFunctor)
{
    // The two axes that each of the last nine is at right angles to.
    static const TINT s_aiAxis1[9] = { 0, 0, 0, 1, 1, 1, 2, 2, 2 };
    static const TINT s_aiAxis2[3] = { 0, 1, 2 };

    TVector4 avAxes[15];
    TFLOAT fEnter = -g_fMaxFloat;
    TFLOAT fExit = g_fMaxFloat;
    TINT aiMins[4];
    TINT aiMaxs[4];
    TINT aiContact[4];
    TINT iNumMins = 0;
    TINT iNumMaxs = 0;
    TINT iNumContact = 0;
    TVector4 avBox[8];
    TVector4 avMoving[8];

    for (TINT i = 0; i < 8; i++) {
        avBox[i] = a_rcBoxCenter + Transform(a_rcMatrix, s_avCorners[i] * a_rcBoxHalf);
        avMoving[i] = a_rcCenter + s_avCorners[i] * a_rcHalfSize;
    }

    for (TINT i = 0; i < 15; i++) {
        if (i < 3) {
            avAxes[i] = s_avAxes[i];
        } else if (i < 6) {
            avAxes[i] = a_rcMatrix.AsBasisVector4((BASISVECTOR)(i - 3));
        } else {
            TINT iAxis1 = s_aiAxis1[i - 6];
            TINT iAxis2 = s_aiAxis2[iAxis1];
            avAxes[i].CrossProduct(s_avAxes[iAxis1], a_rcMatrix.AsBasisVector4((BASISVECTOR)iAxis2));
            avAxes[i].Normalise();
        }

        // The corners of the turned box that are first and last along the axis.
        TFLOAT fBoxMin = g_fMaxFloat;
        TFLOAT fBoxMax = -g_fMaxFloat;
        const TFLOAT fTolerance = 0.01f;
        for (TINT j = 0; j < 8; j++) {
            TFLOAT fPlace = TVector4::DotProduct3(avBox[j], avAxes[i]);
            TFLOAT fDifference = fPlace - fBoxMin;
            if (fDifference < -fTolerance) {
                aiMins[0] = j;
                iNumMins = 1;
                fBoxMin = fPlace;
            } else if (fDifference <= fTolerance && fDifference >= -fTolerance) {
                aiMins[iNumMins++] = j;
            }
            fDifference = fPlace - fBoxMax;
            if (fDifference > fTolerance) {
                fBoxMax = fPlace;
                aiMaxs[0] = j;
                iNumMaxs = 1;
            } else if (fDifference <= fTolerance && fDifference >= -fTolerance) {
                aiMaxs[iNumMaxs++] = j;
            }
        }

        // Where the moving one starts and ends.
        TFLOAT fMin = g_fMaxFloat;
        TFLOAT fMax = -g_fMaxFloat;
        for (TINT j = 0; j < 8; j++) {
            TFLOAT fPlace = TVector4::DotProduct3(avMoving[j], avAxes[i]);
            fMin = TMath::Min(fMin, fPlace);
            fMax = TMath::Max(fMax, fPlace);
        }

        TFLOAT fSpeed = a_rcDirection.DotProduct3(avAxes[i]);

if (fMax < fBoxMin) {
            if (fSpeed <= 0.0f)
                return TFALSE;
            TFLOAT fDistance = fBoxMin - fMax;
            if (fDistance > fEnter) {
                fEnter = fDistance;
                memcpy(aiContact, aiMins, iNumMins * sizeof(TINT));
                iNumContact = iNumMins;
            }
            if (fEnter > a_rfDistance)
                return TFALSE;
            fDistance = fBoxMax - fMin;
            if (fDistance < fExit)
                fExit = fDistance;
            if (fEnter > fExit)
                return TFALSE;
        } else if (fBoxMax < fMin) {
            if (fSpeed >= 0.0f)
                return TFALSE;
            TFLOAT fDistance = fMin - fBoxMax;
            if (fDistance > fEnter) {
                fEnter = fDistance;
                memcpy(aiContact, aiMaxs, iNumMaxs * sizeof(TINT));
                iNumContact = iNumMaxs;
            }
            if (fEnter > a_rfDistance)
                return TFALSE;
            fDistance = fMax - fBoxMin;
            if (fDistance < fExit)
                fExit = fDistance;
            if (fEnter > fExit)
                return TFALSE;
        } else if (fSpeed > 0.0f) {
            TFLOAT fDistance = fBoxMin - fMax;
            if (fDistance > fEnter) {
                fEnter = fDistance;
                memcpy(aiContact, aiMins, iNumMins * sizeof(TINT));
                iNumContact = iNumMins;
            }
            if (fEnter > a_rfDistance)
                return TFALSE;
            fDistance = fBoxMax - fMin;
            if (fDistance < fExit)
                fExit = fDistance;
            if (fEnter > fExit)
                return TFALSE;
        } else if (fSpeed < 0.0f) {
            TFLOAT fDistance = fMin - fBoxMax;
            if (fDistance > fEnter) {
                fEnter = fDistance;
                memcpy(aiContact, aiMaxs, iNumMaxs * sizeof(TINT));
                iNumContact = iNumMaxs;
            }
            if (fEnter > a_rfDistance)
                return TFALSE;
            fDistance = fMax - fBoxMin;
            if (fDistance < fExit)
                fExit = fDistance;
            if (fEnter > fExit)
                return TFALSE;
        }
#undef ENTER
    }

    if (fExit < 0.00001f)
        return TFALSE;

    if (iNumContact == 1) {
        a_rvNormal = s_avCorners[aiContact[0]];
        TMatrix44::TransformVector(a_rvNormal, a_rcMatrix, a_rvNormal);
    } else if (iNumContact == 2) {
        a_rvNormal = s_avCorners[aiContact[1]] + s_avCorners[aiContact[0]];
        TMatrix44::TransformVector(a_rvNormal, a_rcMatrix, a_rvNormal);
    } else if (iNumContact > 2) {
        TVector4 vSide1 = s_avCorners[aiContact[1]] - s_avCorners[aiContact[0]];
        TVector4 vSide2 = s_avCorners[aiContact[2]] - s_avCorners[aiContact[1]];
        a_rcMatrix.TransformVector(vSide1);
        a_rcMatrix.TransformVector(vSide2);
        a_rvNormal.CrossProduct(vSide1, vSide2);
        if (a_rvNormal.DotProduct3(a_rcDirection) > 0.0f)
            a_rvNormal.Negate3(a_rvNormal);
    }
    a_rvNormal.Normalise();
    a_rvNormal.w = 1.0f;
    a_rfDistance = fEnter < 0.0f ? 0.0f : fEnter;
    return TTRUE;
}

// The distance something (0x68 in the owner) says, or the one given.
void ACollisionObject::UseOwnerRadius()
{
    m_uiFlags80 &= ~FLAG_UNK2;
    m_fRadius = *(TFLOAT *)((TUINT8 *)m_pOwner + 0x68);
}

void ACollisionObject::SetRadius(TFLOAT a_fValue)
{
    m_fRadius = a_fValue;
    m_uiFlags80 &= ~FLAG_UNK2;
}

// A vector that a braced list can set (TVector4 has constructors).
struct AVectorInit {
    TFLOAT x, y, z, w;

    TVector4 &AsVector4() { return *(TVector4 *)this; }
};

// Half the size of the box around the turned box.
void ACollisionObject::UpdateBounds()
{
    m_uiFlags80 &= ~FLAG_BOUNDS_DIRTY;
    AVectorInit aAxes[3] = {
        { m_vHalfSize.x, 0.0f, 0.0f, 1.0f },
        { 0.0f, m_vHalfSize.y, 0.0f, 1.0f },
        { 0.0f, 0.0f, m_vHalfSize.z, 1.0f },
    };
    TMatrix44 oInverse = m_oMatrix;
    oInverse.InvertOrthogonal();
    oInverse.RotateVector(aAxes[0].AsVector4());
    oInverse.RotateVector(aAxes[1].AsVector4());
    oInverse.RotateVector(aAxes[2].AsVector4());
    aAxes[0].AsVector4().Abs4();
    aAxes[1].AsVector4().Abs4();
    aAxes[2].AsVector4().Abs4();
    m_vBounds.x = TMath::Max(aAxes[0].x, aAxes[1].x, aAxes[2].x);
    m_vBounds.y = TMath::Max(aAxes[0].y, aAxes[1].y, aAxes[2].y);
    m_vBounds.z = TMath::Max(aAxes[0].z, aAxes[1].z, aAxes[2].z);
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped0() TSTRIPPED;
static TFLOAT UnkStripped0()
{
    return -1.0f;
}

template ACollisionRayHit &T2Vector<ACollisionRayHit, 256>::Back();
