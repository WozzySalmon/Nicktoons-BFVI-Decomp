// Unit 0x7F07B6C0-0x7F07BFFC: a box that moves against the lists of what it
// touches (TUnk7F07B414), and the step it can climb.
#include <new>
#include <string.h>
#include "toshi/TEmptyName.h"
#include "game/ACollisionFunctor.h"
#include "game/TUnk7F07B414.h"
#include "toshi/TMath.h"
#include "toshi/TCollision.h"

// The parts of TStack that only this file has generic code for.
template <class T, TINT C>
TBOOL TStack<T, C>::IsEmpty() const { return m_iTop < 0; }
template <class T, TINT C>
T &TStack<T, C>::Top() { return m_aItems[m_iTop]; }
template <class T, TINT C>
T &TStack<T, C>::Pop() { return m_aItems[m_iTop--]; }
template <class T, TINT C>
TBOOL TStack<T, C>::IsFull() const { return m_iTop > C - 2; }

// Here, so that they come in this order.
template void TStack<TUnk7F07B414Hits *, 32>::Push(TUnk7F07B414Hits *const &a_rItem);
template TBOOL TStack<TUnk7F07B414Hits *, 32>::IsEmpty() const;
template TUnk7F07B414Hits *&TStack<TUnk7F07B414Hits *, 32>::Top();
template TUnk7F07B414Hits *&TStack<TUnk7F07B414Hits *, 32>::Pop();
template TBOOL TStack<TUnk7F07B414Hits *, 32>::IsFull() const;
template TINT TStack<TUnk7F07B414Hits *, 32>::Count() const;
template TUnk7F07B414Hits *&TStack<TUnk7F07B414Hits *, 32>::AtUnsafe(TINT a_iIndex);

// The point of an edge that is closest to a_rcPoint, or TFALSE when that is
// past its ends.
static TBOOL GetClosestPointOnSegment(const TVector4 &a_rcPoint, const TVector4 &a_rcStart, const TVector4 &a_rcEnd, TVector4 &a_rvOut) __asm__("fn_7F07B6C0");
// How steep an edge is, or 0.0f if it is steeper than 45 degrees.
static TFLOAT GetSlope(const TVector4 &a_rcStart, const TVector4 &a_rcEnd) __asm__("fn_7F07B898");
// How high the box has to step to stand on a triangle, or -1.0f if that is
// more than a_fMaxStep.
static void GetTriangleStepHeight(const TVector4 *const *a_ppVertices, TFLOAT a_fMaxStep, const TVector4 &a_rcPosition, TFLOAT &a_rfStep, const TVector4 &a_rcHalfSize);

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT Unk7F07B6C0_Stripped1()
{
    return 1.0f;
}

TBOOL GetClosestPointOnSegment(const TVector4 &a_rcPoint, const TVector4 &a_rcStart, const TVector4 &a_rcEnd, TVector4 &a_rvOut)
{
    TVector4 vToPoint = a_rcPoint - a_rcStart;
    TVector4 vEdge = a_rcEnd - a_rcStart;
    TFLOAT fDistance = TVector4::DotProduct3(vEdge, vToPoint);
    if (fDistance < 0.0f)
        return TFALSE;
    TFLOAT fLength = vEdge.Magnitude();
    fDistance /= fLength;
    TBOOL bResult = TFALSE;
    if (fDistance <= fLength) {
        vEdge.Divide(fLength);
        TVector4 vPoint = a_rcStart + vEdge * fDistance;
        a_rvOut = vPoint;
        bResult = TTRUE;
    }
    return bResult;
}

TFLOAT GetSlope(const TVector4 &a_rcStart, const TVector4 &a_rcEnd)
{
    TFLOAT fHeight = a_rcStart.y - a_rcEnd.y;
    TFLOAT fDistance = TVector4::DistanceXZ(a_rcStart, a_rcEnd);
    if (fDistance >= TMath::Abs(fHeight))
        return fHeight / fDistance;
    return 0.0f;
}

void GetTriangleStepHeight(const TVector4 *const *a_ppVertices, TFLOAT a_fMaxStep, const TVector4 &a_rcPosition, TFLOAT &a_rfStep, const TVector4 &a_rcHalfSize)
{
    TVector4 vPoint1;
    TVector4 vPoint2;
    TFLOAT fStep = 0.0f;
    TFLOAT fSlope1 = 0.0f;
    TFLOAT fSlope2 = 0.0f;
    TINT iTop = 0;
    TBOOL bPoint1 = TFALSE;
    TBOOL bPoint2 = TFALSE;
    // The highest corner (y points down).
    TFLOAT fTop = a_ppVertices[0]->y;
    if (a_ppVertices[1]->y < fTop) {
        fTop = a_ppVertices[1]->y;
        iTop = 1;
    }
    if (a_ppVertices[2]->y < fTop) {
        fTop = a_ppVertices[2]->y;
        iTop = 2;
    }
    switch (iTop) {
    case 0:
        bPoint1 = GetClosestPointOnSegment(a_rcPosition, *a_ppVertices[0], *a_ppVertices[1], vPoint1);
        bPoint2 = GetClosestPointOnSegment(a_rcPosition, *a_ppVertices[0], *a_ppVertices[2], vPoint2);
        if (bPoint1)
            fSlope1 = GetSlope(*a_ppVertices[0], *a_ppVertices[1]);
        if (bPoint2)
            fSlope2 = GetSlope(*a_ppVertices[0], *a_ppVertices[2]);
        break;
    case 1:
        bPoint1 = GetClosestPointOnSegment(a_rcPosition, *a_ppVertices[1], *a_ppVertices[0], vPoint1);
        bPoint2 = GetClosestPointOnSegment(a_rcPosition, *a_ppVertices[1], *a_ppVertices[2], vPoint2);
        if (bPoint1)
            fSlope1 = GetSlope(*a_ppVertices[1], *a_ppVertices[0]);
        if (bPoint2)
            fSlope2 = GetSlope(*a_ppVertices[1], *a_ppVertices[2]);
        break;
    case 2:
        bPoint1 = GetClosestPointOnSegment(a_rcPosition, *a_ppVertices[2], *a_ppVertices[0], vPoint1);
        bPoint2 = GetClosestPointOnSegment(a_rcPosition, *a_ppVertices[2], *a_ppVertices[1], vPoint2);
        if (bPoint1)
            fSlope1 = GetSlope(*a_ppVertices[2], *a_ppVertices[0]);
        if (bPoint2)
            fSlope2 = GetSlope(*a_ppVertices[2], *a_ppVertices[1]);
        break;
    }
    if (!bPoint1 || !bPoint2) {
        a_rfStep = -1.0f;
    } else {
        TFLOAT fRadius = a_rcHalfSize.MagnitudeXZ();
        TFLOAT fRise = fRadius * fSlope1;
        TFLOAT fY = vPoint1.y;
        if (vPoint2.y < fY) {
            fY = vPoint2.y;
            fRise = fRadius * fSlope2;
        }
        if (fY < fTop)
            fY = fTop;
        fStep = a_rcPosition.y - fY;
        if (fStep <= a_fMaxStep && fRise <= a_fMaxStep - fStep) {
            a_rfStep = fStep - fRise + 0.05f;
        } else {
            a_rfStep = -1.0f;
        }
    }
}

ACollisionObject *CollideSweptAABBWithHits(const TVector4 &a_rcFrom, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                          TUnk7F07B414 *a_pHits, ACollisionFunctor *a_pFunctor, TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TUINT &a_ruiUnk,
                          TFLOAT &a_rfStep)
{
    TStack<TUnk7F07B414Hits *, 32> &rHits = a_pHits->m_oInUse;
    const TVector4 *apVertices[3];
    TFLOAT fBest = 1.0f;
    a_rfStep = -1.0f;
    ACollisionObject *pObject = TNULL;
    TUnk7F07B414Hits::Item *pHit = TNULL;
    for (TINT i = 0; i < rHits.Count(); i++) {
        TUnk7F07B414Hits::Item *pItems = rHits.AtUnsafe(i)->m_aItems;
        TINT iNumItems = rHits.AtUnsafe(i)->m_iCount;
        for (TINT j = 0; j < iNumItems; j++) {
            TFLOAT fDistance;
            switch (pItems[j].m_uiType) {
            case TUnk7F07B414Hits::TYPE_Box:
                fDistance = a_rfDistance;
                if (TCollision::AABBSweptvsAABB(a_rcFrom, a_rcHalfSize, a_rcDirection, pItems[j].m_vCenter, pItems[j].m_vHalfSize, a_rvNormal, fDistance)) {
                    pHit = TNULL;
                    pObject = (ACollisionObject *)rHits.AtUnsafe(i)->m_iUnk00;
                    a_rvNormal = TVector4::VEC_ZERO;
                    a_rfDistance = fDistance;
                }
                break;
            case TUnk7F07B414Hits::TYPE_Triangle:
            case TUnk7F07B414Hits::TYPE_Unk2:
            default:
                if (!a_pFunctor || !a_pFunctor->PreFilterAABBPoly(pItems[j].m_vCenter)) {
                    TFLOAT fDot = a_rcDirection.DotProduct3(pItems[j].m_vCenter);
                    if (fDot < 0.0f) {
                        TUnk7F07B414Hits::Item *pTriangle = &pItems[j];
                        fDistance = a_rfDistance;
                        TBOOL bHit;
                        if (pItems[j].m_uiUnk4C) {
                            bHit = TMath::SweptAABBVsTriangle(a_rcFrom, a_rcHalfSize, a_rcDirection, pTriangle->m_apVertices, fDistance);
                        } else {
                            apVertices[0] = &pTriangle->m_vHalfSize;
                            apVertices[1] = &pTriangle->m_vCorner2;
                            apVertices[2] = &pTriangle->m_vCorner3;
                            bHit = TMath::SweptAABBVsTriangle(a_rcFrom, a_rcHalfSize, a_rcDirection, apVertices, fDistance);
                        }
                        // The one that faces the box the most.
                        if (bHit && fDistance <= a_rfDistance && fDot < fBest) {
                            fBest = fDot;
                            pHit = pTriangle;
                            pObject = (ACollisionObject *)rHits.AtUnsafe(i)->m_iUnk00;
                            a_rvNormal = pItems[j].m_vCenter;
                            a_rfDistance = fDistance;
                        }
                    }
                }
                break;
            }
        }
        if (a_rfDistance <= 0.0f)
            break;
    }
    if (pObject && pHit) {
        TVector4 vPosition = a_rcFrom;
        vPosition.y += a_rcHalfSize.y;
        if (pHit->m_uiUnk4C) {
            TVector4 avVertices[3] = { *pHit->m_apVertices[0], *pHit->m_apVertices[1], *pHit->m_apVertices[2] };
            if (a_pFunctor)
                a_pFunctor->AABBSweptHitPoly(avVertices, a_rfDistance);
            GetTriangleStepHeight(pHit->m_apVertices, a_fMaxStep, vPosition, a_rfStep, a_rcHalfSize);
        } else {
            if (a_pFunctor)
                a_pFunctor->AABBSweptHitPoly(&pHit->m_vHalfSize, a_rfDistance);
            // Built in one array and copied to another as a block, as the
            // original does (a struct around the array would do the same).
            const TVector4 *apCorners[3];
            const TVector4 *apHitCorners[3] = { &pHit->m_vHalfSize, &pHit->m_vCorner2, &pHit->m_vCorner3 };
            memcpy(apCorners, apHitCorners, sizeof(apCorners));
            GetTriangleStepHeight(apCorners, a_fMaxStep, vPosition, a_rfStep, a_rcHalfSize);
        }
    }
    return pObject;
}

// Another one.
static TSTRIPPED TFLOAT Unk7F07B6C0_Stripped2()
{
    return -1.0f;
}
