// Unit 0x7F152F7C-0x7F1537D0: AAIPath, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/APathfindingComponent.h"
#include "game/AAINode.h"
#include "game/AAIPath.h"
#include "game/ABaseEntity.h"

AAIPath::OptimiseParams AAIPath::ms_oOptimiseParams = {16.0f, 32.0f, 1.0f, 64};

AAIPath::AAIPath(void *a_pOwner) : TUnk7F0C4B38(a_pOwner) {}

AAIPath::~AAIPath()
{
    ClearPath();
}

void AAIPath::ClearPath()
{
    while (!m_oPath.IsEmpty())
        AAIWaypoint::sm_FreeList.PushBack(m_oPath.PopBack());
}

TFLOAT AAIPath::DistanceTo(const TVector4 &a_rcPosition, AAIWaypoint *a_pWaypoint) const
{
    return TVector4::Distance(a_rcPosition, a_pWaypoint->m_vPosition);
}

void AAIPath::RemoveWaypoints(AAIWaypoint *a_pStart, AAIWaypoint *a_pEnd)
{
    if (a_pStart == a_pEnd) {
        a_pEnd->Remove();
        AAIWaypoint::sm_FreeList.PushBack(a_pEnd);
        return;
    }
    do {
        AAIWaypoint *pWaypoint = a_pStart;
        a_pStart = static_cast<AAIWaypoint *>(a_pStart->m_pNext);
        pWaypoint->Remove();
        AAIWaypoint::sm_FreeList.PushBack(pWaypoint);
    } while (a_pStart != a_pEnd);
    a_pEnd->Remove();
    AAIWaypoint::sm_FreeList.PushBack(a_pEnd);
}

AAIWaypoint *AAIPath::ShortcutPath(AAIWaypoint *a_pStart, AAIWaypoint *a_pTarget, const TVector4 &a_rcPosition)
{
    if (a_pTarget->m_vPosition.IsEqual(a_rcPosition) != TTRUE) {
        AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
        T2DList<AAIWaypoint> &rPath = m_oPath;
        pWaypoint->m_vPosition = a_rcPosition;
        pWaypoint->m_fRadius = 0.01f;
        pWaypoint->m_uiFlags = 0;
        pWaypoint->m_pNode = TNULL;
        rPath.InsertAfter(rPath.Unk7F1BD934(a_pTarget), pWaypoint);
        RemoveWaypoints(a_pStart, a_pTarget);
        return pWaypoint;
    }
    RemoveWaypoints(a_pStart, static_cast<AAIWaypoint *>(a_pTarget->m_pPrev));
    return a_pTarget;
}

TBOOL AAIPath::LookAheadOptimise(const OptimiseParams &a_rcParams, AAIWaypoint *a_pWaypoint, AAIWaypoint *&a_rpNewWaypoint)
{
    TINT iSteps = 0;
    ABaseEntity *pEntity = (ABaseEntity *)m_pOwner;
    TFLOAT fDistanceLeft = a_rcParams.m_fLookAheadDistance - DistanceTo(pEntity->m_oMatrix.GetTranslation(), a_pWaypoint);
    if (fDistanceLeft < 0.1f)
        return TFALSE;
    return LookAheadOptimiseRecursive(a_pWaypoint, a_pWaypoint->m_vPosition, a_rcParams, TFALSE, fDistanceLeft, iSteps, a_pWaypoint, a_rpNewWaypoint);
}

TBOOL AAIPath::LookAheadOptimiseRecursive(AAIWaypoint *a_pWaypoint, const TVector4 &a_rcPosition, const OptimiseParams &a_rcParams, TBOOL a_bCanShortcut, TFLOAT &a_rfDistanceLeft, TINT &a_riSteps, AAIWaypoint *a_pStartWaypoint, AAIWaypoint *&a_rpNewWaypoint)
{
    if (!(a_rfDistanceLeft <= 0.0f) && a_riSteps++ < a_rcParams.m_iMaxSteps) {
        AAIWaypoint *pNext = static_cast<AAIWaypoint *>(a_pWaypoint->m_pNext);
        // Never across a jump link.
        if (a_pWaypoint->m_pNode != TNULL && pNext->m_pNode != TNULL) {
            AAILink *pLink = a_pWaypoint->m_pNode->GetLinkTo(pNext->m_pNode);
            if (pLink != TNULL && pLink->m_uiMoveType == AAILink::MOVETYPE_Jump)
                return TFALSE;
        }
        if (AAIWaypointIsFlagSet(a_pWaypoint, AAIWaypoint::FLAG_Jump) || AAIWaypointIsFlagSet(pNext, AAIWaypoint::FLAG_Jump))
            return TFALSE;
        TFLOAT fDistance = DistanceTo(a_rcPosition, pNext);
        TVector4 vPosition;
        AAIWaypoint *pWaypoint;
        if (!(fDistance >= a_rcParams.m_fStep * 1.1f)) {
            // The next waypoint is within a step.
            pWaypoint = pNext;
            vPosition = pNext->m_vPosition;
            a_rfDistanceLeft -= fDistance;
            if (pWaypoint == m_oPath.Back()) {
                if (a_bCanShortcut && CanOptimise(pWaypoint) && CanShortcut(vPosition)) {
                    a_rpNewWaypoint = ShortcutPath(a_pStartWaypoint, pWaypoint, vPosition);
                    return TTRUE;
                }
                return TFALSE;
            }
        } else {
            const TVector4 &rcFrom = a_pWaypoint->m_vPosition;
            TVector4 vDirection = pNext->m_vPosition - rcFrom;
            vDirection.Normalise();
            pWaypoint = a_pWaypoint;
            vPosition = a_rcPosition + vDirection * a_rcParams.m_fStep;
            a_rfDistanceLeft -= a_rcParams.m_fStep;
        }
        ABaseEntity *pEntity = (ABaseEntity *)m_pOwner;
        if (LookAheadOptimiseRecursive(pWaypoint, vPosition, a_rcParams, TVector4::Distance(pEntity->m_oMatrix.GetTranslation(), vPosition) <= a_rcParams.m_fShortcutDistance, a_rfDistanceLeft, a_riSteps, a_pStartWaypoint, a_rpNewWaypoint))
            return TTRUE;
    }
    if (a_bCanShortcut && CanOptimise(a_pWaypoint) && CanShortcut(a_rcPosition)) {
        a_rpNewWaypoint = ShortcutPath(a_pStartWaypoint, a_pWaypoint, a_rcPosition);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AAIPath::CanShortcut(const TVector4 &a_rcPosition) const
{
    AAIMoveProbe *pProbe = ((ABaseEntity *)m_pOwner)->Unk7F0C2928()->m_pMoveProbe;
    TVector4 vGoal = a_rcPosition;
    return pProbe->CheckGroundMove(((ABaseEntity *)m_pOwner)->m_oMatrix.GetTranslation(), vGoal, 2) == AAIMoveProbe::PROBERESULT_Clear;
}

TBOOL AAIPath::CanOptimise(AAIWaypoint *a_pWaypoint) const
{
    return !AAIWaypointIsFlagSet(a_pWaypoint, AAIWaypoint::FLAG_Unk1);
}

AAIWaypoint *AAIPath::OptimisePath(AAIWaypoint *a_pStartWaypoint)
{
    if (a_pStartWaypoint == m_oPath.Back())
        return a_pStartWaypoint;
    AAIWaypoint *pNewWaypoint = TNULL;
    if (LookAheadOptimise(ms_oOptimiseParams, a_pStartWaypoint, pNewWaypoint))
        return pNewWaypoint;
    AAIWaypoint *pNext = static_cast<AAIWaypoint *>(a_pStartWaypoint->m_pNext);
    if (CanOptimise(a_pStartWaypoint) && CanShortcut(pNext->m_vPosition)) {
        pNewWaypoint = ShortcutPath(a_pStartWaypoint, pNext, pNext->m_vPosition);
        return pNewWaypoint;
    }
    return a_pStartWaypoint;
}

TFLOAT AAIPath::UnkStripped(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0:
        return 0.0f;
    case 1:
        return 1.0f;
    case 2:
        return 30.0f;
    case 3:
        return 0.017453294f;
    case 4:
        return 0.16666667f;
    default:
        return 0.01f;
    }
}
