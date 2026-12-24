// Unit 0x7F18EDFC-0x7F18FCB0: collision tests of boxes
// (include/toshi/TCollision.h).

#include <new>
#include "toshi/TCollision.h"
#include "toshi/TMath.h"

extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue); // sqrtf
extern const TFLOAT lbl_80136CD0 __asm__("lbl_80136CD0"); // the largest float

// 1.0f, -1.0f or 0.0f.
static inline TFLOAT GetSign(TFLOAT a_fValue)
{
    if (a_fValue > 0.0f)
        return 1.0f;
    if (a_fValue < 0.0f)
        return -1.0f;
    return 0.0f;
}

TBOOL TCollision::AABBvsAABB(const TVector4 &a_rcCenter1, const TVector4 &a_rcHalfSize1, const TVector4 &a_rcCenter2,
                  const TVector4 &a_rcHalfSize2)
{
    if (a_rcCenter1.x - a_rcHalfSize1.x > a_rcCenter2.x + a_rcHalfSize2.x ||
        a_rcCenter1.x + a_rcHalfSize1.x < a_rcCenter2.x - a_rcHalfSize2.x ||
        a_rcCenter1.y - a_rcHalfSize1.y > a_rcCenter2.y + a_rcHalfSize2.y ||
        a_rcCenter1.y + a_rcHalfSize1.y < a_rcCenter2.y - a_rcHalfSize2.y ||
        a_rcCenter1.z - a_rcHalfSize1.z > a_rcCenter2.z + a_rcHalfSize2.z ||
        a_rcCenter1.z + a_rcHalfSize1.z < a_rcCenter2.z - a_rcHalfSize2.z)
        return TFALSE;
    return TTRUE;
}

// The origin (OPCODE's Point::Zero does the same). An inline: with the 1.0f in
// it, fn_7F18EEA0 loads the constant where the original does.
static inline void SetOrigin(TVector4 &a_rVector)
{
    a_rVector.x = a_rVector.y = a_rVector.z = 0.0f;
    a_rVector.w = 1.0f;
}

TBOOL TCollision::AABBSweptvsAABB(const TVector4 &a_rcCenter1, const TVector4 &a_rcHalfSize1, const TVector4 &a_rcDirection,
                  const TVector4 &a_rcCenter2, const TVector4 &a_rcHalfSize2, TVector4 &a_rNormal,
                  TFLOAT &a_rfDistance)
{
    TFLOAT fEnter = -lbl_80136CD0;
    TFLOAT fExit = lbl_80136CD0;
    TINT iAxis = -1;

    for (TINT i = 0; i < 3; i++) {
        if (a_rcDirection[i] < -1.1920929e-7f) {
            if (a_rcCenter1[i] + a_rcHalfSize1[i] < a_rcCenter2[i] - a_rcHalfSize2[i])
                return TFALSE;

            TFLOAT fOneOverDir = 1.0f / a_rcDirection[i];
            TFLOAT fOffset = a_rcCenter2[i] - a_rcCenter1[i];
            TFLOAT fSize = a_rcHalfSize2[i] + a_rcHalfSize1[i];
            TFLOAT fT = (fOffset + fSize) * fOneOverDir;
            if (fT > fEnter) {
                fEnter = fT;
                iAxis = i;
            }
            fExit = TMath::Min(fExit, (fOffset - fSize) * fOneOverDir);
        } else if (a_rcDirection[i] > 1.1920929e-7f) {
            if (a_rcCenter1[i] - a_rcHalfSize1[i] > a_rcCenter2[i] + a_rcHalfSize2[i])
                return TFALSE;

            TFLOAT fOneOverDir = 1.0f / a_rcDirection[i];
            TFLOAT fOffset = a_rcCenter2[i] - a_rcCenter1[i];
            TFLOAT fSize = a_rcHalfSize2[i] + a_rcHalfSize1[i];
            TFLOAT fT = (fOffset - fSize) * fOneOverDir;
            if (fT > fEnter) {
                fEnter = fT;
                iAxis = i;
            }
            fExit = TMath::Min(fExit, (fOffset + fSize) * fOneOverDir);
        } else {
            TFLOAT fOffset = a_rcCenter2[i] - a_rcCenter1[i];
            TFLOAT fSize = a_rcHalfSize2[i] + a_rcHalfSize1[i];
            if (fOffset - fSize > -1.1920929e-7f || fOffset + fSize < 1.1920929e-7f)
                return TFALSE;
        }
    }

    if (fEnter <= fExit && fEnter <= a_rfDistance) {
        SetOrigin(a_rNormal);
        TFLOAT fSign = GetSign(a_rcDirection[iAxis]);
        a_rNormal[iAxis] = -fSign;
        a_rfDistance = TMath::Max(0.0f, fEnter);
        return TTRUE;
    }
    return TFALSE;
}

TINT TCollision::AABBSweptvsPlane(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                 const TPlane &a_rcPlane, TFLOAT &a_rfDistance)
{
    const TVector4 &rcPlane = a_rcPlane.AsVector4();
    if (rcPlane.DotProduct3(a_rcDirection) >= 0.0f)
        return 0;

    TVector4 vecAbs = rcPlane;
    TFLOAT fPlaneDistance = rcPlane.w;
    vecAbs.Abs4();
    TFLOAT fSize = vecAbs.DotProduct3(a_rcHalfSize);
    TFLOAT fDistance = rcPlane.DotProduct3(a_rcCenter);
    if (TMath::Abs(fDistance - fPlaneDistance) > fSize) {
        TFLOAT fT = (fSize + fPlaneDistance - fDistance) / TVector4::DotProduct3(rcPlane, a_rcDirection * a_rfDistance);
        if (fT < 0.0f || fT > 1.0f)
            return 0;

        TVector4 vecEnd = a_rcCenter + a_rcDirection * fT * a_rfDistance;
        a_rfDistance = TVector4::Distance(vecEnd, a_rcCenter);
        return 1;
    }
    a_rfDistance = 0.0f;
    return 2;
}

// The corners of the unit box, then its 12 edges (start, end); scaled by
// half the box's size. Aligned, as they are read as vectors.
static const TFLOAT s_afCorners[8][4] __attribute__((aligned(16))) = {
    {-1.0f, -1.0f, 1.0f, 1.0f},  {-1.0f, 1.0f, 1.0f, 1.0f},  {1.0f, -1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f},    {-1.0f, -1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f, 1.0f},
    {1.0f, -1.0f, -1.0f, 1.0f},  {1.0f, 1.0f, -1.0f, 1.0f},
};

static const TFLOAT s_afEdges[24][4] __attribute__((aligned(16))) = {
    {-1.0f, -1.0f, -1.0f, 1.0f}, {1.0f, -1.0f, -1.0f, 1.0f},
    {-1.0f, -1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f, 1.0f},
    {1.0f, 1.0f, -1.0f, 1.0f}, {1.0f, -1.0f, -1.0f, 1.0f},
    {1.0f, 1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f, 1.0f},
    {-1.0f, -1.0f, 1.0f, 1.0f}, {1.0f, -1.0f, 1.0f, 1.0f},
    {-1.0f, -1.0f, 1.0f, 1.0f}, {-1.0f, 1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, -1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f}, {-1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, -1.0f, -1.0f, 1.0f}, {-1.0f, -1.0f, 1.0f, 1.0f},
    {-1.0f, 1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, 1.0f, 1.0f},
    {1.0f, -1.0f, -1.0f, 1.0f}, {1.0f, -1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, -1.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f},
};

TBOOL TCollision::AABBSweptvsTriangle(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                  const TVector4 *const *a_ppVertices, TFLOAT &a_rfDistance)
{
    {
        TVector4 vecEdge1;
        TVector4 vecEdge2;
        TVector4 vecNormal;

        vecEdge1 = *a_ppVertices[1] - *a_ppVertices[0];
        vecEdge2 = *a_ppVertices[2] - *a_ppVertices[0];
        vecNormal.CrossProduct(vecEdge1, vecEdge2);
        vecNormal.Normalise();

        // Moving away from the triangle.
        if (vecNormal.DotProduct3(a_rcDirection) >= 0.0f)
            return TFALSE;
    }

    TBOOL bHit = TFALSE;
    TFLOAT fT;

    // The box's corners against the triangle.
    TVector4 vecCorner;
    for (TINT i = 0; i < 8; i++) {
        vecCorner.MultiplyAdd(a_rcCenter, reinterpret_cast<const TVector4 *>(s_afCorners)[i], a_rcHalfSize);
        if (TMath::RayVsTriangle(vecCorner, a_rcDirection, a_ppVertices, fT) && fT > -1.1920929e-7f && fT < a_rfDistance) {
            a_rfDistance = fT;
            bHit = TTRUE;
            if (fT <= 0.0f)
                return TTRUE;
        }
    }

    // The triangle's vertices moving the other way against the box.
    TVector4 vecBackDir = a_rcDirection;
    vecBackDir.Negate3(vecBackDir);
    for (TINT i = 0; i < 3; i++) {
        if (TMath::RayVsAABB(*a_ppVertices[i], vecBackDir, a_rcCenter, a_rcHalfSize, fT) && fT > -1.1920929e-7f && fT < a_rfDistance) {
            a_rfDistance = fT;
            bHit = TTRUE;
            if (fT <= 0.0f)
                return TTRUE;
        }
    }

    // The box's leading edges against the triangle.
    TVector4 aEdgeDirs[3];
    TMath::GetSweptSegmentTriangleEdgeDirs(a_ppVertices, aEdgeDirs);
    const TVector4 *apEdgeDirs[3] = {&aEdgeDirs[0], &aEdgeDirs[1], &aEdgeDirs[2]};

    // Never read.
    static TFLOAT s_fOneOverSqrt8 = 1.0f / fn_7F1E897C(8.0f);

    for (TINT i = 0; i < 12; i++) {
        const TVector4 &rcEdgeStart = reinterpret_cast<const TVector4 *>(s_afEdges)[i * 2];
        const TVector4 &rcEdgeEnd = reinterpret_cast<const TVector4 *>(s_afEdges)[i * 2 + 1];
        TVector4 vecMid;
        vecMid.Add(rcEdgeStart, rcEdgeEnd);
        if (TVector4::DotProduct3(vecMid, a_rcDirection) < 0.0f)
            continue;

        TVector4 vecStart;
        TVector4 vecEnd;
        vecStart.MultiplyAdd(a_rcCenter, rcEdgeStart, a_rcHalfSize);
        vecEnd.MultiplyAdd(a_rcCenter, rcEdgeEnd, a_rcHalfSize);

        // The edge's axis.
        TVector4 vecEdge;
        vecEdge.Substract(rcEdgeEnd, rcEdgeStart);
        vecEdge.Abs4();
        TINT iAxis;
        if (vecEdge.x > vecEdge.y) {
            TBOOL bGreater = vecEdge.z > vecEdge.x;
            iAxis = bGreater * 2;
        } else {
            iAxis = vecEdge.z > vecEdge.y ? 2 : 1;
        }

        if (TMath::SweptSegmentVsTriangle(vecStart, vecEnd, a_rcHalfSize[iAxis] * 2.0f, a_rcDirection, a_ppVertices,
                                          apEdgeDirs, a_rfDistance)) {
            bHit = TTRUE;
            if (a_rfDistance <= 0.0f)
                return TTRUE;
        }
    }
    return bHit;
}

void TCollision::AABBSweptArea(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                 TFLOAT a_fDistance, TVector4 &a_rOutCenter, TVector4 &a_rOutHalfSize)
{
    a_rOutCenter = a_rcDirection;
    a_rOutCenter.Multiply(a_fDistance * 0.5f);
    a_rOutHalfSize = a_rOutCenter;
    a_rOutHalfSize.Abs4();
    a_rOutHalfSize.Add(a_rcHalfSize);
    a_rOutCenter.Add(a_rcCenter);
}

// Gottschalk's 15 axes on which the boxes can be apart: the sides of each, and
// the products of their edges.
TBOOL TCollision::AABBvsOBB(const TVector4 &a_rcCenter1, const TVector4 a_vHalfSize1, const TVector4 a_vCenter2,
                  const TMatrix44 &a_rcMatrix2, const TVector4 &a_rcHalfSize2)
{
    TVector4 vecT = a_vCenter2 - a_rcCenter1;

    TFLOAT aafR[4][4];
    TFLOAT fA, fB, fT;
    TINT i;

    for (i = 0; i < 3; i++) {
        aafR[i][0] = a_rcMatrix2.AsBasisVector4(BASISVECTOR_RIGHT).m_af[i];
        aafR[i][1] = a_rcMatrix2.AsBasisVector4(BASISVECTOR_UP).m_af[i];
        aafR[i][2] = a_rcMatrix2.AsBasisVector4(BASISVECTOR_FORWARD).m_af[i];
        TFLOAT fA = a_vHalfSize1.m_af[i];
        fB = a_rcHalfSize2.x * TMath::Abs(aafR[i][0]) + a_rcHalfSize2.y * TMath::Abs(aafR[i][1]) + a_rcHalfSize2.z * TMath::Abs(aafR[i][2]);
        fT = TMath::Abs(vecT.m_af[i]);
        if (fT > fA + fB)
            return TFALSE;
    }

    for (i = 0; i < 3; i++) {
        fA = a_vHalfSize1.x * TMath::Abs(aafR[0][i]) + a_vHalfSize1.y * TMath::Abs(aafR[1][i]) + a_vHalfSize1.z * TMath::Abs(aafR[2][i]);
        fB = a_rcHalfSize2[i];
        fT = TMath::Abs(vecT.x * aafR[0][i] + vecT.y * aafR[1][i] + vecT.z * aafR[2][i]);
        if (fT > fA + fB)
            return TFALSE;
    }

    fA = a_vHalfSize1.y * TMath::Abs(aafR[2][0]) + a_vHalfSize1.z * TMath::Abs(aafR[1][0]);
    fB = a_rcHalfSize2.y * TMath::Abs(aafR[0][2]) + a_rcHalfSize2.z * TMath::Abs(aafR[0][1]);
    fT = TMath::Abs(vecT.z * aafR[1][0] - vecT.y * aafR[2][0]);
    if (fT > fA + fB)
        return TFALSE;

    fA = a_vHalfSize1.y * TMath::Abs(aafR[2][1]) + a_vHalfSize1.z * TMath::Abs(aafR[1][1]);
    fB = a_rcHalfSize2.x * TMath::Abs(aafR[0][2]) + a_rcHalfSize2.z * TMath::Abs(aafR[0][0]);
    fT = TMath::Abs(vecT.z * aafR[1][1] - vecT.y * aafR[2][1]);
    if (fT > fA + fB)
        return TFALSE;

    fA = a_vHalfSize1.y * TMath::Abs(aafR[2][2]) + a_vHalfSize1.z * TMath::Abs(aafR[1][2]);
    fB = a_rcHalfSize2.x * TMath::Abs(aafR[0][1]) + a_rcHalfSize2.y * TMath::Abs(aafR[0][0]);
    fT = TMath::Abs(vecT.z * aafR[1][2] - vecT.y * aafR[2][2]);
    if (fT > fA + fB)
        return TFALSE;

    fA = a_vHalfSize1.x * TMath::Abs(aafR[2][0]) + a_vHalfSize1.z * TMath::Abs(aafR[0][0]);
    fB = a_rcHalfSize2.y * TMath::Abs(aafR[1][2]) + a_rcHalfSize2.z * TMath::Abs(aafR[1][1]);
    fT = TMath::Abs(vecT.x * aafR[2][0] - vecT.z * aafR[0][0]);
    if (fT > fA + fB)
        return TFALSE;

    fA = a_vHalfSize1.x * TMath::Abs(aafR[2][1]) + a_vHalfSize1.z * TMath::Abs(aafR[0][1]);
    fB = a_rcHalfSize2.x * TMath::Abs(aafR[1][2]) + a_rcHalfSize2.z * TMath::Abs(aafR[1][0]);
    fT = TMath::Abs(vecT.x * aafR[2][1] - vecT.z * aafR[0][1]);
    if (fT > fA + fB)
        return TFALSE;

    fA = a_vHalfSize1.x * TMath::Abs(aafR[2][2]) + a_vHalfSize1.z * TMath::Abs(aafR[0][2]);
    fB = a_rcHalfSize2.x * TMath::Abs(aafR[1][1]) + a_rcHalfSize2.y * TMath::Abs(aafR[1][0]);
    fT = TMath::Abs(vecT.x * aafR[2][2] - vecT.z * aafR[0][2]);
    if (fT > fA + fB)
        return TFALSE;

    fA = a_vHalfSize1.x * TMath::Abs(aafR[1][0]) + a_vHalfSize1.y * TMath::Abs(aafR[0][0]);
    fB = a_rcHalfSize2.y * TMath::Abs(aafR[2][2]) + a_rcHalfSize2.z * TMath::Abs(aafR[2][1]);
    fT = TMath::Abs(vecT.y * aafR[0][0] - vecT.x * aafR[1][0]);
    if (fT > fA + fB)
        return TFALSE;

    fA = a_vHalfSize1.x * TMath::Abs(aafR[1][1]) + a_vHalfSize1.y * TMath::Abs(aafR[0][1]);
    fB = a_rcHalfSize2.x * TMath::Abs(aafR[2][2]) + a_rcHalfSize2.z * TMath::Abs(aafR[2][0]);
    fT = TMath::Abs(vecT.y * aafR[0][1] - vecT.x * aafR[1][1]);
    if (fT > fA + fB)
        return TFALSE;

    fA = a_vHalfSize1.x * TMath::Abs(aafR[1][2]) + a_vHalfSize1.y * TMath::Abs(aafR[0][2]);
    fB = a_rcHalfSize2.x * TMath::Abs(aafR[2][1]) + a_rcHalfSize2.y * TMath::Abs(aafR[2][0]);
    fT = TMath::Abs(vecT.y * aafR[0][2] - vecT.x * aafR[1][2]);
    return fT <= fA + fB;
}
