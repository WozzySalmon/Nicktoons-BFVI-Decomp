// Unit 0x7F082750-0x7F085F78: TUnk7F082750, the collision object
// (include/game/TUnk7F082750.h), from Nicktoons Unite!'s with turned boxes.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TPlane.h"
#include "game/TUnk7F081F48.h"
#include "game/TUnk7F082750.h"

// Whether two boxes touch.
TBOOL fn_7F18EDFC(const TVector4 &a_rcCenter1, const TVector4 &a_rcHalfSize1, const TVector4 &a_rcCenter2,
                  const TVector4 &a_rcHalfSize2) __asm__("fn_7F18EDFC");
// Whether a box and a turned box touch.
TBOOL fn_7F18F8C0(const TVector4 &a_rcCenter1, TVector4 a_vHalfSize1, TVector4 a_vCenter2,
                  const TMatrix44 &a_rcMatrix2, const TVector4 &a_rcHalfSize2) __asm__("fn_7F18F8C0");

TUnk7F082750::TUnk7F082750(TObject *a_pOwner, TINT a_iType, TINT a_iFlags)
{
    m_vCenter = TVector4::VEC_ZERO;
    m_vHalfSize = TVector4::VEC_ZERO;
    m_oMatrix = TMatrix44::IDENTITY;
    m_uiFlags80 = FLAG_UNK2 | FLAG_BOUNDS_DIRTY;
    m_pUnk84 = TNULL;
    m_pOwner = a_pOwner;
    m_iUnk8C = a_iFlags;
    m_iType = a_iType;
    m_fUnk94 = -1.0f;
}

TUnk7F082750::~TUnk7F082750()
{
}

TBOOL TUnk7F082750::Unk7F082B14(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance, TINT a_iUnk)
{
    TBOOL bResult;
    if (m_pUnk84 != TNULL) {
        bResult = m_pUnk84->Unk7F082084((TINT)&a_rcOrigin, (TINT)&a_rcDirection, (TINT)&a_rfDistance, a_iUnk);
    } else if (!IsOriented()) {
        bResult = TMath::RayVsAABB(a_rcOrigin, a_rcDirection, m_vCenter, m_vHalfSize, a_rfDistance);
    } else {
        bResult = Unk7F083DC0(a_rcOrigin, a_rcDirection, m_vCenter, m_oMatrix, m_vHalfSize, a_rfDistance);
    }
    return bResult;
}

TBOOL TUnk7F082750::Unk7F082BC4(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                                TUnk7F081930Items *a_pHits, TINT a_iUnk)
{
    TBOOL bResult;
    if (m_pUnk84 != TNULL) {
        bResult = m_pUnk84->Unk7F081FC8((TINT)&a_rcOrigin, (TINT)&a_rcDirection, (TINT)&a_rfDistance, (TINT)a_pHits, a_iUnk);
        if (bResult && (m_iType == 1 || m_iType == 2))
            a_pHits->Back().m_pOwner = m_pOwner;
    } else {
        TBOOL bHit;
        if (IsOriented())
            bHit = Unk7F083DC0(a_rcOrigin, a_rcDirection, m_vCenter, m_oMatrix, m_vHalfSize, a_rfDistance);
        else
            bHit = TMath::RayVsAABB(a_rcOrigin, a_rcDirection, m_vCenter, m_vHalfSize, a_rfDistance);
        bResult = bHit;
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
TBOOL TUnk7F082750::Unk7F082CC0(const TVector4 &a_rCenter, TFLOAT a_fRadius, const TVector4 &a_rDirection, TFLOAT *a_pDistance,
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
    oPlane.Unk7F2948EC(aCorners[A].AsVector3(), aCorners[B].AsVector3(), aCorners[C].AsVector3());     \
    if (TMath::SweptSphereVsTriangle(a_rCenter, a_fRadius, a_rDirection, apVertices, fDistance, oPlane, vNormal) && \
        !(fDistance > *a_pDistance)) {                                                                \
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

TBOOL TUnk7F082750::Unk7F083978(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection, TFLOAT *a_pfDistance,
                                TVector4 *a_pvNormal, TINT a_iUnk1, TFLOAT a_fUnk, TINT a_iUnk2, TINT a_iUnk3)
{
    TBOOL bResult;
    if (m_pUnk84 != TNULL) {
        bResult = m_pUnk84->Unk7F0822AC((TINT)&a_rcCenter, a_fRadius, (TINT)&a_rcDirection, (TINT)a_pfDistance,
                                        (TINT)a_pvNormal, a_fUnk, a_iUnk1, a_iUnk3, a_iUnk2);
    } else if (!IsOriented()) {
        bResult = Unk7F082CC0(a_rcCenter, a_fRadius, a_rcDirection, a_pfDistance, a_pvNormal, m_vCenter, m_vHalfSize);
    } else {
        bResult = Unk7F083EA8(a_rcCenter, a_fRadius, a_rcDirection, a_pfDistance, a_pvNormal, m_vCenter, m_oMatrix, m_vHalfSize);
    }
    return bResult;
}

TBOOL TUnk7F082750::Unk7F083A34(const TVector4 &a_rSphere, const TVector4 &a_rCenter, const TVector4 &a_rHalf)
{
    TVector4 vDelta = a_rSphere - a_rCenter;
    TFLOAT fX = __builtin_fabsf(vDelta.x);
    TFLOAT fY = __builtin_fabsf(vDelta.y);
    TFLOAT fZ = __builtin_fabsf(vDelta.z);
    TFLOAT fDX = fX - a_rHalf.x;
    TFLOAT fDY = fY - a_rHalf.y;
    TFLOAT fDZ = fZ - a_rHalf.z;
    TFLOAT fRadius = a_rSphere.w;
    if (!(fX > a_rHalf.x)) {
        if (!(fY > a_rHalf.y)) {
            if (!(fZ > a_rHalf.z))
                return TTRUE;
            return fDZ <= fRadius;
        } else {
            if (!(fZ > a_rHalf.z))
                return fDY <= fRadius;
            return fDY * fDY + fDZ * fDZ <= fRadius * fRadius;
        }
    } else {
        if (!(fY > a_rHalf.y)) {
            if (!(fZ > a_rHalf.z))
                return fDX <= fRadius;
            return fDX * fDX + fDZ * fDZ <= fRadius * fRadius;
        } else {
            if (fZ <= a_rHalf.z)
                return fDX * fDX + fDY * fDY <= fRadius * fRadius;
            return fDX * fDX + fDY * fDY + fDZ * fDZ <= fRadius * fRadius;
        }
    }
}

TBOOL TUnk7F082750::Unk7F083B64(const TVector4 &a_rcSphere, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
{
    if (m_pUnk84 != TNULL)
        return m_pUnk84->Unk7F08211C((TINT)&a_rcSphere, a_i2, a_i3, a_i4, a_i5);
    if (IsOriented()) {
        TVector4 vSphere = a_rcSphere;
        vSphere -= m_vCenter;
        m_oMatrix.RotateVector(vSphere);
        return Unk7F083A34(vSphere, TVector4::VEC_ZERO, m_vHalfSize);
    }
    return Unk7F083A34(a_rcSphere, m_vCenter, m_vHalfSize);
}

void TUnk7F082750::Unk7F083C38(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUnk7F07B414Hits *a_pHits, TINT a_iUnk)
{
    if (m_pUnk84 != TNULL) {
        m_pUnk84->Unk7F0826D0((TINT)&a_rcCenter, (TINT)&a_rcHalfSize, (TINT)a_pHits, a_iUnk);
    } else if (fn_7F18EDFC(a_rcCenter, a_rcHalfSize, m_vCenter, m_vHalfSize)) {
        TUnk7F07B414Hits::Item *pItem = &a_pHits->m_aItems[a_pHits->m_iCount++];
        pItem->m_uiType = 1;
        pItem->m_vCenter = m_vCenter;
        pItem->m_vHalfSize = m_vHalfSize;
    }
}

TBOOL TUnk7F082750::Unk7F083D00(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TINT a_i3, TINT a_i4)
{
    TBOOL bResult;
    if (m_pUnk84 != TNULL) {
        bResult = m_pUnk84->Unk7F082624((TINT)&a_rcCenter, (TINT)&a_rcHalfSize, a_i3, a_i4);
    } else if (!IsOriented()) {
        bResult = fn_7F18EDFC(a_rcCenter, a_rcHalfSize, m_vCenter, m_vHalfSize);
    } else {
        bResult = fn_7F18F8C0(a_rcCenter, a_rcHalfSize, m_vCenter, m_oMatrix, m_vHalfSize);
    }
    return bResult;
}

TBOOL TUnk7F082750::Unk7F083DC0(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, const TVector4 &a_rcCenter,
                                const TMatrix44 &a_rcMatrix, TVector4 a_vHalfSize, TFLOAT &a_rfDistance)
{
    TVector4 vOrigin = a_rcOrigin;
    vOrigin -= a_rcCenter;
    a_rcMatrix.TransformVector(vOrigin);
    TVector4 vDirection = a_rcDirection;
    a_rcMatrix.TransformVector(vDirection);
    return TMath::RayVsAABB(vOrigin, vDirection, TVector4::VEC_ZERO, a_vHalfSize, a_rfDistance);
}

// The distance something (0x68 in the owner) says, or the one given.
void TUnk7F082750::Unk7F085B8C()
{
    m_uiFlags80 &= ~FLAG_UNK2;
    m_fUnk94 = *(TFLOAT *)((TUINT8 *)m_pOwner + 0x68);
}

void TUnk7F082750::Unk7F085BA8(TFLOAT a_fValue)
{
    m_fUnk94 = a_fValue;
    m_uiFlags80 &= ~FLAG_UNK2;
}

template TUnk7F081930Item &T2Vector<TUnk7F081930Item, 256>::Back();
