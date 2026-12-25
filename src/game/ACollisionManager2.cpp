// Unit 0x7F07BFFC-0x7F07DE98: the collision world (include/game/ACollisionManager2.h),
// the list of collision objects and the queries on it. Nicktoons Unite!'s is
// game/ACollisionManager2.cpp.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "toshi/T2DList.h"
#include "toshi/TStack.h"
#include "game/ACollisionModelSet.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "game/ABaseEntity.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionModelInstance.h"
#include "game/AEntityHash.h"
#include "toshi/TMath.h"

template <> ACollisionManager2 *TSingleton<ACollisionManager2>::ms_pSingleton = TNULL;

// A hit object that isn't solid: the functor hears of it once the nearest
// solid hit is known.
struct ANonSolidHit {
    TFLOAT m_fDistance;      // 0x0
    ACollisionObject *m_pObject; // 0x4
};

ACollisionManager2::ACollisionManager2() {}
ACollisionManager2::~ACollisionManager2() {}

// Whether a sphere touches a box.
static TBOOL SphereVsAABB(const TVector4 &a_rcCentre, TFLOAT a_fRadius, const TVector4 &a_rcMin, const TVector4 &a_rcMax);
static TBOOL SphereVsAABB(const TVector4 &a_rcCentre, TFLOAT a_fRadius, const TVector4 &a_rcMin, const TVector4 &a_rcMax)
{
    if (a_rcCentre.x + a_fRadius < a_rcMin.x || a_rcCentre.y + a_fRadius < a_rcMin.y ||
        a_rcCentre.z + a_fRadius < a_rcMin.z || a_rcCentre.x - a_fRadius > a_rcMax.x ||
        a_rcCentre.y - a_fRadius > a_rcMax.y || a_rcCentre.z - a_fRadius > a_rcMax.z)
        return TFALSE;
    return TTRUE;
}

// The first object a box touches.
ACollisionObject *ACollisionManager2::CollideAABB(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, ACollisionObject *a_pIgnore,
                                        ACollisionFunctor *a_pFilter, TINT a_iFlags, TINT a_iMask, TINT a_iGroupMask)
{
    ACollisionObject *pObject;
    TFLOAT fRadius = a_rcTo.Magnitude();
    if (!(a_iFlags & 2)) {
        T2DList<ACollisionObject>::Iterator it = m_oList.Begin();
        T2DList<ACollisionObject>::Iterator end = m_oList.End();
        for (; it != end; ++it) {
            ACollisionObject *pNode = it;
            pObject = pNode;
            if (a_pIgnore == pObject)
                continue;
            if (!SphereVsAABB(a_rcFrom, fRadius, pObject->m_vMin, pObject->m_vMax))
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == TTRUE;
            if (bSkip)
                continue;
            if (pObject->CollideAABB(a_rcFrom, a_rcTo, a_iGroupMask, a_pFilter)) {
                if (pObject->IsInGroup(a_iMask) || (a_pFilter && a_pFilter->HitNonSolidObject(pObject)))
                    return pObject;
            }
        }
    }
    if ((a_iFlags & 1) == 0) {
        TFLOAT fRange = TMath::Max(a_rcTo.x, TMath::Max(a_rcTo.y, a_rcTo.z));
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(a_rcFrom, fRange, &uiCount, TNULL, 0, 500, 0, 1);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if ((a_iFlags & 8) && (pResults[i].m_pEntity->GetFlags() & 8))
                continue;
            if ((a_iFlags & 0x20) && (pResults[i].m_pEntity->GetFlags() & AEntityFlags::FLAG_Player))
                continue;
            pObject = pResults[i].m_pEntity->GetCollisionObject();
            if (a_pIgnore == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == TTRUE;
            if (bSkip)
                continue;
            if (pObject->CollideAABB(a_rcFrom, a_rcTo, a_iGroupMask, a_pFilter)) {
                if (pObject->IsInGroup(a_iMask) || (a_pFilter && a_pFilter->HitNonSolidObject(pObject)))
                    return pObject;
            }
        }
    }
    return TNULL;
}

ACollisionObject *ACollisionManager2::CollideSweptAABB(const TVector4 &a_rcFrom, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                                        TFLOAT &a_rfDistance, TVector4 &a_rvNormal, TFLOAT a_fStepHeight, TFLOAT &a_rfStep,
                                        ACollisionObject *a_pIgnore, ACollisionFunctor *a_pFunctor, TINT a_iFlags,
                                        TUINT32 a_uiMask, TINT a_iGroupMask)
{
    TStack<ANonSolidHit, 64> oNonSolid(-1);
    ACollisionObject *pResult = TNULL;
    TFLOAT fBest = a_rfDistance;
    a_rfStep = -2.0f;
    TFLOAT fRadius = a_rfDistance * 0.5f;
    TVector4 vCentre = a_rcFrom + a_rcDirection * fRadius;
    TFLOAT fBestStep = -1.0f;
    fRadius += a_rcHalfSize.Magnitude();
    if ((a_iFlags & 1) == 0) {
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vCentre, fRadius, &uiCount, TNULL, 1, 500, 0, 1);
        for (TUINT32 i = 0; i < uiCount; i++) {
            ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
            if ((a_iFlags & 8) && (pEntity->GetFlags() & 8))
                continue;
            if ((a_iFlags & 0x20) && (pEntity->GetFlags() & AEntityFlags::FLAG_Player))
                continue;
            ACollisionObject *pObject = pEntity->GetCollisionObject();
            if (a_pIgnore == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFunctor)
                bSkip = a_pFunctor->HitIgnorableObject(pObject) == TTRUE;
            if (bSkip)
                continue;
            TVector4 vNormal;
            a_rfDistance = fBest;
            if (pObject->CollideSweptAABB(a_rcFrom, a_rcHalfSize, a_rcDirection, a_rfDistance, vNormal, a_fStepHeight, a_rfStep, a_iGroupMask,
                                     a_pFunctor)) {
                if (a_rfDistance >= fBest)
                    continue;
                if (!pObject->IsInGroup(a_uiMask)) {
                    if (a_pFunctor) {
                        ANonSolidHit oItem = { a_rfDistance, pObject };
                        oNonSolid.Push(oItem);
                    }
                } else {
                    if (!pObject->m_pModelInstance && a_pFunctor && a_pFunctor->PreFilterSweptAABBPoly(vNormal, TNULL))
                        continue;
                    fBest = a_rfDistance;
                    a_rvNormal = vNormal;
                    pResult = pObject;
                    if (a_rfStep > 0.0f)
                        fBestStep = a_rfStep;
                    if (fBest > 0.0f)
                        continue;
                    a_rfDistance = 0.0f;
                    return pResult;
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        T2DList<ACollisionObject>::Iterator it = m_oList.Begin();
        T2DList<ACollisionObject>::Iterator end = m_oList.End();
        for (; it != end; ++it) {
            ACollisionObject *pObject = it;
            if (a_pIgnore == pObject)
                continue;
            if (!SphereVsAABB(vCentre, fRadius, pObject->m_vMin, pObject->m_vMax))
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFunctor)
                bSkip = a_pFunctor->HitIgnorableObject(pObject) == TTRUE;
            if (bSkip)
                continue;
            TVector4 vNormal;
            a_rfDistance = fBest;
            if (pObject->CollideSweptAABB(a_rcFrom, a_rcHalfSize, a_rcDirection, a_rfDistance, vNormal, a_fStepHeight, a_rfStep, a_iGroupMask,
                                     a_pFunctor)) {
                if (a_rfDistance >= fBest)
                    continue;
                if (!pObject->IsInGroup(a_uiMask)) {
                    if (a_pFunctor) {
                        ANonSolidHit oItem = { a_rfDistance, pObject };
                        oNonSolid.Push(oItem);
                    }
                } else {
                    if (!pObject->m_pModelInstance && a_pFunctor && a_pFunctor->PreFilterSweptAABBPoly(vNormal, TNULL))
                        continue;
                    fBest = a_rfDistance;
                    a_rvNormal = vNormal;
                    pResult = pObject;
                    if (a_rfStep > 0.0f)
                        fBestStep = a_rfStep;
                    if (fBest <= 0.0f) {
                        a_rfDistance = 0.0f;
                        return pResult;
                    }
                }
            }
        }
    }
    if (a_pFunctor) {
        for (TUINT i = 0; i < oNonSolid.Count(); i++) {
            if (oNonSolid.AtUnsafe(i).m_fDistance <= fBest)
                a_pFunctor->HitNonSolidObject(oNonSolid.AtUnsafe(i).m_pObject);
        }
    }
    if (pResult)
        a_rfStep = fBestStep;
    return pResult;
}

ACollisionObject *ACollisionManager2::CollideRay(const TVector4 &a_rcStart, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                                        ACollisionRayHits *a_pHits, ACollisionObject *a_pIgnore, ACollisionFunctor *a_pFilter,
                                        TINT a_iFlags, TINT a_iMask, TINT a_iGroupMask)
{
    TFLOAT fInitial = a_rfDistance;
    TFLOAT fBest = fInitial;
    ACollisionObject *pResult = TNULL;
    if ((a_iFlags & 1) == 0) {
        TFLOAT fHalf = fInitial * 0.5f;
        TVector4 vCentre = a_rcStart + a_rcDirection * fHalf;
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vCentre, fHalf, &uiCount, TNULL, 0, 500, 0, 1);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if ((a_iFlags & 8) && (pResults[i].m_pEntity->GetFlags() & 8))
                continue;
            if ((a_iFlags & 0x20) && (pResults[i].m_pEntity->GetFlags() & AEntityFlags::FLAG_Player))
                continue;
            ACollisionObject *pObject = pResults[i].m_pEntity->GetCollisionObject();
            if (a_pIgnore == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == TTRUE;
            if (bSkip)
                continue;
            TFLOAT fNear, fFar;
            if (TMath::RayVsCircle3D(a_rcStart, a_rcDirection, pObject->m_vCenter, pObject->GetRadius(), fNear, fFar) <= 0)
                continue;
            a_rfDistance = fInitial;
            if (pObject->CollideRay(a_rcStart, a_rcDirection, a_rfDistance, a_pHits, a_iGroupMask)) {
                if (pObject->IsInGroup(a_iMask) || (a_pFilter && a_pFilter->HitNonSolidObject(pObject))) {
                    if (a_pHits == TNULL)
                        return pResults[i].m_pEntity->GetCollisionObject();
                    if (a_rfDistance >= fBest)
                        continue;
                    pResult = pResults[i].m_pEntity->GetCollisionObject();
                    fBest = a_rfDistance;
                    if (fBest > 0.0f)
                        continue;
                    a_rfDistance = 0.0f;
                    return pResult;
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        T2DList<ACollisionObject>::Iterator it = m_oList.Begin();
        T2DList<ACollisionObject>::Iterator end = m_oList.End();
        for (; it != end; ++it) {
            ACollisionObject *pObject = it;
            TFLOAT fNear, fFar;
            if (TMath::RayVsCircle3D(a_rcStart, a_rcDirection, pObject->m_vCenter, pObject->GetRadius(), fNear, fFar) <= 0)
                continue;
            a_rfDistance = fInitial;
            if (a_pIgnore == pObject)
                continue;
            if (pObject->CollideRay(a_rcStart, a_rcDirection, a_rfDistance, a_pHits, a_iGroupMask)) {
                if (pObject->IsInGroup(a_iMask) || (a_pFilter && a_pFilter->HitNonSolidObject(pObject))) {
                    if (a_pHits == TNULL)
                        return pObject;
                    if (a_rfDistance >= fBest)
                        continue;
                    fBest = a_rfDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    a_rfDistance = 0.0f;
                    return pResult;
                }
            }
        }
    }
    if (pResult)
        a_rfDistance = fBest;
    return pResult;
}

TBOOL ACollisionManager2::CollideRayUp(TFLOAT &a_rfDistance, ACollisionObject *a_pIgnore, const TVector4 &a_rcStart, TVector4 &a_rvGround,
                                TVector4 &a_rvNormal)
{
    TFLOAT fInitial = a_rfDistance;
    if (fInitial <= 0.0f)
        return TFALSE;
    {
        ACollisionRayHits oHits;
        ACollisionObject *pHit = GetSingleton()->CollideRay(a_rcStart, TVector4::VEC_POSY, a_rfDistance, &oHits, a_pIgnore, TNULL, 10,
                                                         -0xB1, 0x27);
        if (pHit && (TUINT)(pHit->m_iType - 1) <= 1 && a_rfDistance >= 0.0f) {
            a_rvGround = a_rcStart + TVector4::VEC_POSY * a_rfDistance;
            a_rvNormal = TVector4::VEC_NEGY;
            return TTRUE;
        }
    }
    a_rfDistance = fInitial;
    {
        ACollisionRayHits oHits;
        ACollisionObject *pHit = GetSingleton()->CollideRay(a_rcStart, TVector4::VEC_POSY, a_rfDistance, &oHits, a_pIgnore, TNULL, 1,
                                                         -0xB1, 0x27);
        if (pHit) {
            ACollisionRayHits *pHits = &oHits;
            ACollisionRayHits::Iterator it = pHits->Begin();
            ACollisionRayHits::Iterator end = pHits->End();
            if (it != end) {
                a_rvGround = a_rcStart + TVector4::VEC_POSY * a_rfDistance;
                TVector4 vNormal = GetHitNormal(it.Get());
                a_rvNormal = vNormal;
                return TTRUE;
            }
        }
    }
    a_rfDistance = fInitial;
    return TFALSE;
}

ACollisionObject *ACollisionManager2::CollideRaySolidFast(const TVector4 &a_rcStart, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                                        ACollisionObject *a_pIgnore, ACollisionFunctor *a_pFilter, TINT a_iFlags, TINT a_iMask,
                                        TINT a_iGroupMask)
{
    if (a_rfDistance <= 0.0f)
        return TNULL;
    TFLOAT fBest = a_rfDistance;
    ACollisionObject *pResult = TNULL;
    if ((a_iFlags & 1) == 0) {
        TFLOAT fHalf = fBest * 0.5f;
        TVector4 vCentre = a_rcStart + a_rcDirection * fHalf;
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vCentre, fHalf, &uiCount, TNULL, 0, 500, 0, 1);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if ((a_iFlags & 8) && (pResults[i].m_pEntity->GetFlags() & 8))
                continue;
            if ((a_iFlags & 0x20) && (pResults[i].m_pEntity->GetFlags() & AEntityFlags::FLAG_Player))
                continue;
            ACollisionObject *pObject = pResults[i].m_pEntity->GetCollisionObject();
            if (a_pIgnore == pObject || pObject == TNULL)
                continue;
            TFLOAT fNear, fFar;
            if (TMath::RayVsCircle3D(a_rcStart, a_rcDirection, pObject->m_vCenter, pObject->GetRadius(), fNear, fFar) <= 0)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == TTRUE;
            if (bSkip)
                continue;
            a_rfDistance = fBest;
            if (pObject->CollideRay(a_rcStart, a_rcDirection, a_rfDistance, a_iGroupMask)) {
                if (pObject->IsInGroup(a_iMask)) {
                    if (a_rfDistance >= fBest)
                        continue;
                    pResult = pResults[i].m_pEntity->GetCollisionObject();
                    fBest = a_rfDistance;
                    if (fBest > 0.0f)
                        continue;
                    a_rfDistance = 0.0f;
                    return pResult;
                } else if (a_pFilter) {
                    a_pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        T2DList<ACollisionObject>::Iterator it = m_oList.Begin();
        T2DList<ACollisionObject>::Iterator end = m_oList.End();
        for (; it != end; ++it) {
            ACollisionObject *pObject = it;
            TFLOAT fNear, fFar;
            if (TMath::RayVsCircle3D(a_rcStart, a_rcDirection, pObject->m_vCenter, pObject->GetRadius(), fNear, fFar) <= 0)
                continue;
            a_rfDistance = fBest;
            if (a_pIgnore == pObject)
                continue;
            if (pObject->CollideRay(a_rcStart, a_rcDirection, a_rfDistance, a_iGroupMask)) {
                if (pObject->IsInGroup(a_iMask)) {
                    if (a_rfDistance >= fBest)
                        continue;
                    fBest = a_rfDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    a_rfDistance = 0.0f;
                    return pResult;
                } else if (a_pFilter) {
                    a_pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    return pResult;
}

ACollisionObject *ACollisionManager2::CollideSweptSphere(const TVector4 &a_rcStart, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                                        TFLOAT &a_rfDistance, TVector4 *a_pvNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep,
                                        ACollisionFunctor *a_pFunctor, ACollisionObject *a_pIgnore, TINT a_iMask, TINT a_iFlags,
                                        TUINT a_uiGroupMask)
{
    ACollisionObject *pResult = TNULL;
    TFLOAT fBest = a_rfDistance;
    TStack<ANonSolidHit, 64> oNonSolid(-1);
    TFLOAT fRadius = fBest * 0.5f;
    TVector4 vCentre = a_rcStart + a_rcDirection * fRadius;
    fRadius += a_fRadius;
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vCentre, fRadius, &uiCount, TNULL, 0, 500, 0, 1);
    if ((a_iFlags & 1) == 0) {
        for (TUINT32 i = 0; i < uiCount; i++) {
            ACollisionObject *pObject = GetHashResult(pResults, i).m_pEntity->GetCollisionObject();
            if (a_pIgnore == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFunctor)
                bSkip = a_pFunctor->HitIgnorableObject(pObject) == TTRUE;
            if (bSkip)
                continue;
            a_rfDistance = fBest;
            if (pObject->CollideSweptSphere(a_rcStart, a_fRadius, a_rcDirection, &a_rfDistance, a_pvNormal, a_fMaxStep, a_pfStep,
                                     a_pFunctor, a_uiGroupMask)) {
                if (a_rfDistance >= fBest)
                    continue;
                if (pObject->IsInGroup(a_iMask)) {
                    fBest = a_rfDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    a_rfDistance = 0.0f;
                    return pResult;
                } else if (a_pFunctor) {
                    ANonSolidHit oItem = { a_rfDistance, pObject };
                    oNonSolid.Push(oItem);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        T2DList<ACollisionObject>::Iterator it = m_oList.Begin();
        T2DList<ACollisionObject>::Iterator end = m_oList.End();
        for (; it != end; ++it) {
            ACollisionObject *pObject = it;
            if (a_pIgnore == pObject)
                continue;
            if (!SphereVsAABB(vCentre, fRadius, pObject->m_vMin, pObject->m_vMax))
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFunctor)
                bSkip = a_pFunctor->HitIgnorableObject(pObject) == TTRUE;
            if (bSkip)
                continue;
            a_rfDistance = fBest;
            if (pObject->CollideSweptSphere(a_rcStart, a_fRadius, a_rcDirection, &a_rfDistance, a_pvNormal, a_fMaxStep, a_pfStep,
                                     a_pFunctor, a_uiGroupMask)) {
                if (a_rfDistance >= fBest)
                    continue;
                if (pObject->IsInGroup(a_iMask)) {
                    fBest = a_rfDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    a_rfDistance = 0.0f;
                    return pResult;
                } else if (a_pFunctor) {
                    ANonSolidHit oItem = { a_rfDistance, pObject };
                    oNonSolid.Push(oItem);
                }
            }
        }
    }
    if (a_pFunctor) {
        for (TUINT i = 0; i < oNonSolid.Count(); i++) {
            if (oNonSolid.AtUnsafe(i).m_fDistance <= fBest)
                a_pFunctor->HitNonSolidObject(oNonSolid.AtUnsafe(i).m_pObject);
        }
    }
    return pResult;
}

void ACollisionManager2::AddObject(ACollisionObject *a_pObject)
{
    m_oList.PushBack(a_pObject);
}

void ACollisionManager2::CollectHits(ACollisionHitPool *a_pHits, const ACollisionManager2BoxQuery *a_pQuery, TINT a_iGroupMask)
{
    const TVector4 &rcCentre = a_pQuery->m_vCentre;
    const TVector4 &rcExtents = a_pQuery->m_vExtents;
    ACollisionObject *pObject;
    TFLOAT fRadius = rcExtents.Magnitude();
    if (!(a_pQuery->m_iFlags & 2)) {
        T2DList<ACollisionObject>::Iterator it = m_oList.Begin();
        T2DList<ACollisionObject>::Iterator end = m_oList.End();
        for (; it != end; ++it) {
            pObject = it;
            if (a_pQuery->m_pIgnored == pObject)
                continue;
            if (!pObject->IsInGroup(a_pQuery->m_iMask))
                continue;
            if (!SphereVsAABB(rcCentre, fRadius, pObject->m_vMin, pObject->m_vMax))
                continue;
            ACollisionHits *pHits = a_pHits->Allocate((TINT)pObject);
            pObject->CollideBox(rcCentre, rcExtents, pHits, a_iGroupMask);
            if (pHits->m_iCount <= 0)
                a_pHits->Free(pHits);
        }
    }
    if ((a_pQuery->m_iFlags & 1) == 0) {
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(rcCentre, fRadius, &uiCount, a_pQuery->m_pFilter, 0, 500, 0, 1);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if ((a_pQuery->m_iFlags & 8) && (pResults[i].m_pEntity->GetFlags() & 8))
                continue;
            if ((a_pQuery->m_iFlags & 0x20) && (pResults[i].m_pEntity->GetFlags() & AEntityFlags::FLAG_Player))
                continue;
            pObject = pResults[i].m_pEntity->GetCollisionObject();
            if (a_pQuery->m_pIgnored == pObject || pObject == TNULL)
                continue;
            if (!pObject->IsInGroup(a_pQuery->m_iMask))
                continue;
            ACollisionHits *pHits = a_pHits->Allocate((TINT)pObject);
            if (!pHits)
                break;
            pObject->CollideBox(rcCentre, rcExtents, pHits, a_iGroupMask);
            if (pHits->m_iCount <= 0)
                a_pHits->Free(pHits);
        }
    }
}

// The original constants end with an unread 0.0f and -1.0f, of a function the
// linker removed.
static TSTRIPPED void ACollisionManager2_Stripped(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.0f;
    a_pfOut[1] = -1.0f;
}
