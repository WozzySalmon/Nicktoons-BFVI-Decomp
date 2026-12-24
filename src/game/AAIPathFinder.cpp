// Unit 0x7F1476D4-0x7F148E00: AAIPathFinder, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAIPathFinder.h"
#include "game/AAINetwork.h"
#include "game/AAIPath.h"
#include "game/ABaseEntity.h"
#include "game/APathfindingComponent.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "toshi/TMath.h"

// An entity's path finding component (a helper in OpenToshi's file too).
static inline APathfindingComponent *GetPathfinding(ABaseEntity *a_pEntity)
{
    return a_pEntity->GetPathfinding();
}

AAIPathFinder::AAIPathFinder(ABaseEntity *a_pEntity)
    : AEntityComponent(a_pEntity), m_iStaleFlags(0xFF)
{
}

AAIPathFinder::~AAIPathFinder()
{
}

TBOOL AAIPathFinder::Unk7F147758(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TObject *a_pObstruction)
{
    return TFALSE;
}

// How long ago the motor may have left the ground to jump or walk from it
// (read from .sdata2).
extern const TFLOAT g_fOnGroundTime __asm__("lbl_80136B44");

TINT AAIPathFinder::PathFindLocal(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath, TFLOAT a_fRadius)
{
    a_pPath->ClearPath();
    if (TVector4::DistanceSq(a_rvStart, a_rvGoal) < a_fRadius * a_fRadius)
        return 2;

    APathfindingComponent *pPathfinding = GetPathfinding(GetEntity());
    TBOOL bWalk = pPathfinding->IsFlagged(APathfindingComponent::FLAG_Walk);
    TBOOL bFly = pPathfinding->IsFlagged(APathfindingComponent::FLAG_Fly);
    TBOOL bJump = pPathfinding->CanJump();
    TBOOL bClimb = TFALSE;
    TBOOL bOnGround = pPathfinding->GetMotor()->IsOnGround(g_fOnGroundTime);

    TINT iResult = -1;
    if (bWalk && bOnGround) {
        iResult = PathFindLocal_Imp(a_rvStart, a_rvGoal, a_pPath, a_fRadius, MOVEKIND_Ground);
        if (iResult > 0)
            return iResult;
    }
    if (bClimb) {
        iResult = PathFindLocal_Imp(a_rvStart, a_rvGoal, a_pPath, a_fRadius, MOVEKIND_Climb);
        if (iResult > 0)
            return iResult;
    }
    if (bJump && (bOnGround || bClimb)) {
        iResult = PathFindLocal_Imp(a_rvStart, a_rvGoal, a_pPath, a_fRadius, MOVEKIND_Jump);
        if (iResult > 0)
            return iResult;
    }
    if (bFly) {
        iResult = PathFindLocal_Imp(a_rvStart, a_rvGoal, a_pPath, a_fRadius, MOVEKIND_Fly);
        if (iResult > 0)
            return iResult;
    }
    return iResult;
}

TINT AAIPathFinder::PathFindLocal_Imp(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath,
                                      TFLOAT a_fRadius, TINT a_eMoveKind)
{
    a_pPath->ClearPath();
    TINT iResult = 3;
    TVector4 vStart = a_rvStart;
    TVector4 vGoal = a_rvGoal;
    AAIMoveProbe *pProbe = GetPathfinding(GetEntity())->GetMoveProbe();

    switch (a_eMoveKind) {
    case MOVEKIND_Ground:
        iResult = pProbe->CheckGroundMove(vStart, vGoal, GetPathfinding(GetEntity())->GetCollisionFlags() | 0x10);
        if (!IsBlocked(iResult)) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            AAIWaypointInit(pWaypoint, vGoal, a_fRadius);
            a_pPath->m_oPath.PushBack(pWaypoint);
            return 1;
        }
        break;
    case MOVEKIND_Jump:
        iResult = pProbe->CheckJumpMove(vStart, vGoal, GetPathfinding(GetEntity())->GetCollisionFlags());
        if (!IsBlocked(iResult)) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            AAIWaypointInit(pWaypoint, vGoal, a_fRadius);
            AAIWaypointSetFlag(pWaypoint, AAIWaypoint::FLAG_Jump);
            a_pPath->m_oPath.PushBack(pWaypoint);
            return 1;
        }
        break;
    case MOVEKIND_Fly:
        iResult = pProbe->CheckFlyMove(vStart, vGoal, GetPathfinding(GetEntity())->GetCollisionFlags());
        if (!IsBlocked(iResult)) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            AAIWaypointInit(pWaypoint, a_rvGoal, a_fRadius);
            AAIWaypointSetFlag(pWaypoint, AAIWaypoint::FLAG_Fly);
            a_pPath->m_oPath.PushBack(pWaypoint);
            return 1;
        }
        break;
    case MOVEKIND_Climb:
        iResult = pProbe->CheckClimbMove(vStart, vGoal, GetPathfinding(GetEntity())->GetCollisionFlags());
        if (!IsBlocked(iResult)) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            AAIWaypointInit(pWaypoint, a_rvGoal, a_fRadius);
            AAIWaypointSetFlag(pWaypoint, AAIWaypoint::FLAG_Climb);
            a_pPath->m_oPath.PushBack(pWaypoint);
            return 1;
        }
        break;
    }

    APathfindingComponent::Obstruction &rObstruction = GetPathfinding(GetEntity())->GetObstruction();

    if (IsBlocked(iResult) && a_eMoveKind == MOVEKIND_Ground && rObstruction.m_pObject != TNULL &&
        rObstruction.m_pObject->m_iType == 2) {
        ABaseEntity *pObstruction = (ABaseEntity *)rObstruction.m_pObject->m_pOwner;
        const TVector4 &rvStart = vStart;
        TFLOAT fDistSq = (vGoal.x - rvStart.x) * (vGoal.x - rvStart.x) + (vGoal.z - rvStart.z) * (vGoal.z - rvStart.z);
        AGndMotorComponent *pOurMotor = GetPathfinding(GetEntity())->GetMotor();
        AGndMotorComponent *pTheirMotor = GetPathfinding(pObstruction)->GetMotor();

        if (fDistSq > 4.0f) {
            iResult = pProbe->CheckGroundMove(vStart, vGoal, 0x12);
        } else if (TVector4::DotProduct3(pTheirMotor->GetDesiredFacing(), pOurMotor->GetDesiredFacing()) > 0.0f &&
                   pOurMotor->GetCurrentSpeed() > 0.1f &&
                   (TMath::Abs(pOurMotor->GetCurrentSpeed() - pTheirMotor->GetCurrentSpeed()) < 0.2f ||
                    pTheirMotor->GetCurrentSpeed() > pOurMotor->GetCurrentSpeed())) {
            vGoal = a_rvGoal;
            iResult = pProbe->CheckGroundMove(vStart, vGoal, 0x12);
        } else if (Unk7F147758(a_rvStart, a_rvGoal, rObstruction.m_pObject->m_pOwner)) {
            vGoal = a_rvGoal;
            iResult = pProbe->CheckGroundMove(vStart, vGoal, 0x12);
        }

        if (!IsBlocked(iResult)) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            AAIWaypointInit(pWaypoint, vGoal, a_fRadius);
            a_pPath->m_oPath.PushBack(pWaypoint);
            return 1;
        }
    }

    if (IsBlocked(iResult)) {
        if (GetPathfinding(GetEntity())->IsFlagged(APathfindingComponent::FLAG_Triangulate)) {
            TVector4 vApex;
            TVector4 vDelta = vGoal - a_rvStart;
            if (Triangulate(a_rvStart, a_rvGoal, vApex, vDelta.Magnitude(), a_eMoveKind)) {
                AAIWaypoint *pGoal = AAIWaypoint::GetFreeWaypoint();
                AAIWaypoint *pApex = AAIWaypoint::GetFreeWaypoint();
                AAIWaypointInit(pGoal, a_rvGoal, 0.01f);
                AAIWaypointInit(pApex, vApex, 0.01f);
                a_pPath->m_oPath.PushBack(pApex);
                a_pPath->m_oPath.PushBack(pGoal);
                return 1;
            }
        }
        if (rObstruction.m_pObject != TNULL) {
            TUINT uiType = rObstruction.m_pObject->m_iType;
            if ((uiType - 1) <= 1)
                return -2;
            if (uiType == 0)
                return -1;
        }
        return -1;
    }
    return 1;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped0() TSTRIPPED;
static TFLOAT UnkStripped0()
{
    return 0.01f;
}

TINT AAIPathFinder::PathFindNetwork(AAINode *a_pStart, AAINode *a_pEnd, AAIPath *a_pPath)
{
    TINT iPathLength;
    AAINode **ppPath = AAINetwork::GetSingleton()->FindPath(a_pStart, a_pEnd, GetEntity(), iPathLength, m_iStaleFlags, 0, TNULL);

    if (ppPath) {
        AAIWaypoint *pPrevious = TNULL;
        a_pPath->ClearPath();

        TINT i;
        while ((i = --iPathLength) >= 0) {
            AAINode *pNode = ppPath[i];
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            pWaypoint->m_vPosition = pNode->m_vPosition;
            pWaypoint->m_fRadius = 0.01f;
            pWaypoint->m_pNode = pNode;
            pWaypoint->m_uiFlags = 0;
            a_pPath->m_oPath.PushBack(pWaypoint);

            // The waypoints of a jump link get a wider radius.
            if (pPrevious != TNULL && pPrevious->m_pNode->GetLinkTo(pNode)->m_uiMoveType == AAILink::MOVETYPE_Jump) {
                pPrevious->m_fRadius = 0.05f;
                pWaypoint->m_fRadius = 0.05f;
            }

            pPrevious = pWaypoint;
        }

        return 1;
    }

    return -1;
}

TINT AAIPathFinder::PathFindNetwork(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath, TFLOAT a_fRadius)
{
    TINT iStartMoveKind;
    AAINode *pStartNode = GetClosestReachableNode(a_rvStart, m_oStartCache, iStartMoveKind, TFALSE,
                                                  GetPathfinding(GetEntity())->GetCollisionFlags());

    if (pStartNode != TNULL && PathFindLocal(a_rvStart, pStartNode->m_vPosition, a_pPath, 0.01f) > 0) {
        TINT iEndMoveKind;
        AAINode *pEndNode = GetClosestReachableNode(a_rvGoal, m_oEndCache, iEndMoveKind, TTRUE,
                                                    GetPathfinding(GetEntity())->GetCollisionFlags());

        if (pEndNode != TNULL && pEndNode->m_uiSegmentID == pStartNode->m_uiSegmentID &&
            PathFindLocal(pEndNode->m_vPosition, a_rvGoal, a_pPath, a_fRadius) > 0 &&
            PathFindNetwork(pStartNode, pEndNode, a_pPath) > 0) {
            AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
            AAIWaypointInit(pWaypoint, a_rvGoal, 0.01f);
            a_pPath->m_oPath.PushBack(pWaypoint);

            // The start node's move kind marks the last waypoint and the end
            // node's the first (as in OpenToshi).
            switch (iStartMoveKind) {
            case MOVEKIND_Fly:
                AAIWaypointSetFlag(pWaypoint, AAIWaypoint::FLAG_Fly);
                break;
            case MOVEKIND_Jump:
                AAIWaypointSetFlag(pWaypoint, AAIWaypoint::FLAG_Jump);
                break;
            }
            switch (iEndMoveKind) {
            case MOVEKIND_Fly:
                AAIWaypointSetFlag(a_pPath->m_oPath.Front(), AAIWaypoint::FLAG_Fly);
                break;
            case MOVEKIND_Jump:
                AAIWaypointSetFlag(a_pPath->m_oPath.Front(), AAIWaypoint::FLAG_Jump);
                break;
            }
            return 1;
        }
    }

    return -1;
}

// Always TTRUE (Nicktoons Unite! has a test of the entity's here).
static inline TBOOL CanJumpTo(ABaseEntity *a_pEntity, const TVector4 &a_rvStart, const TVector4 &a_rvGoal)
{
    APathfindingComponent *pPathfinding = GetPathfinding(a_pEntity);
    return TTRUE;
}

// The node cache's search range (read from .sdata2).
extern const TFLOAT g_fNodeRange __asm__("lbl_80136C38");

AAINode *AAIPathFinder::GetClosestReachableNode(const TVector4 &a_rvPosition, AAINodeCache &a_rCache, TINT &a_rMoveKind,
                                                TBOOL a_bFromNode, TUINT32 a_uiProbeFlags)
{
    if (a_rCache.m_iFilledSize == 0 || TVector4::DistanceSq(a_rCache.m_vPosition, a_rvPosition) > 0.2f * 0.2f) {
        AAINetwork::ClosestNodes &rNodes = AAINetwork::GetSingleton()->GetClosestNodes2(a_rvPosition, 1, g_fNodeRange, 0xFF);
        for (TINT i = 0; i < rNodes.Size(); i++)
            a_rCache.m_apNodes[i] = rNodes.At(i).m_pNode;
        a_rCache.m_iFilledSize = rNodes.Size();
        a_rCache.m_vPosition = a_rvPosition;
    }

    AAIMoveProbe *pProbe = GetPathfinding(GetEntity())->GetMoveProbe();
    // Built from the entity's box and never read.
    TVector4 vOffset(0.0f, -GetPathfinding(GetEntity())->GetEntity()->GetHalfSize().y, 0.0f, 1.0f);
    TINT iNumNodes = a_rCache.m_iFilledSize;
    TVector4 vGoal = a_rvPosition;
    TVector4 vStart = a_rvPosition;
    // DEADLOCAL: 16 bytes of the original's frame that no instruction touches
    // (Nicktoons Unite!'s version has them too). The type and name are guesses.
    TVector4 vUnused;
    APathfindingComponent *pPathfinding = GetPathfinding(GetEntity());
    TBOOL bJump = pPathfinding->CanJump();
    TBOOL bGround = pPathfinding->IsFlagged(APathfindingComponent::FLAG_Walk);
    TBOOL bFly = pPathfinding->IsFlagged(APathfindingComponent::FLAG_Fly);

    if (bGround) {
        for (TINT i = 0; i < iNumNodes; i++) {
            if (!a_rCache.m_apNodes[i]->IsFlagged(8))
                continue;
            if (a_bFromNode) {
                vStart = a_rCache.m_apNodes[i]->m_vPosition;
                vGoal = a_rvPosition;
            } else {
                vGoal = a_rCache.m_apNodes[i]->m_vPosition;
            }
            if (pProbe->CheckGroundMove(vStart, vGoal, a_uiProbeFlags | 0x10) == AAIMoveProbe::PROBERESULT_Clear) {
                a_rMoveKind = MOVEKIND_Ground;
                return a_rCache.m_apNodes[i];
            }
        }
    }
    if (bJump) {
        vStart = vGoal = a_rvPosition;
        for (TINT i = 0; i < iNumNodes; i++) {
            if (!a_rCache.m_apNodes[i]->IsFlagged(8))
                continue;
            if (a_bFromNode)
                vStart = a_rCache.m_apNodes[i]->m_vPosition;
            else
                vGoal = a_rCache.m_apNodes[i]->m_vPosition;
            if (CanJumpTo(GetEntity(), vStart, vGoal) &&
                pProbe->CheckJumpMove(vStart, vGoal, a_uiProbeFlags) == AAIMoveProbe::PROBERESULT_Clear) {
                a_rMoveKind = MOVEKIND_Jump;
                return a_rCache.m_apNodes[i];
            }
        }
    }
    if (bFly) {
        vStart = vGoal = a_rvPosition;
        for (TINT i = 0; i < iNumNodes; i++) {
            if (!a_rCache.m_apNodes[i]->IsFlagged(8))
                continue;
            if (a_bFromNode)
                vStart = a_rCache.m_apNodes[i]->m_vPosition;
            else
                vGoal = a_rCache.m_apNodes[i]->m_vPosition;
            if (pProbe->CheckFlyMove(vStart, vGoal, a_uiProbeFlags) == AAIMoveProbe::PROBERESULT_Clear) {
                a_rMoveKind = MOVEKIND_Fly;
                return a_rCache.m_apNodes[i];
            }
        }
    }
    return TNULL;
}

TBOOL AAIPathFinder::Triangulate(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TVector4 &a_rvOutApex,
                                 TFLOAT a_fDistance, TINT a_eMoveKind)
{
    if (a_eMoveKind != MOVEKIND_Ground)
        return TFALSE;

    TINT iResult = 3;
    TVector4 vDirection = a_rvGoal - a_rvStart;
    vDirection.NormaliseXZ();
    TVector4 vSide;
    vSide.CrossProduct(vDirection, TVector4::VEC_NEGY);
    TVector4 vEnd;
    TVector4 vGoal;
    vEnd = a_rvStart + vDirection * a_fDistance;

    TFLOAT fStep = GetPathfinding(GetEntity())->GetEntity()->GetHalfSize().x * 4.0f;
    TVector4 avApexes[2];
    TINT iNumApexes = 0;
    TINT iApex = -1;
    TVector4 vApex = vEnd - vSide * fStep * 1.0f;
    do {
        if (iApex != 0)
            avApexes[iNumApexes++] = vApex;
        iApex++;
        vApex += vSide * fStep;
    } while (iApex <= 1);

    AAIMoveProbe *pProbe = GetPathfinding(GetEntity())->GetMoveProbe();

    for (TINT i = 0; i < iNumApexes; i++) {
        a_rvOutApex = avApexes[i];
        switch (a_eMoveKind) {
        case MOVEKIND_Ground:
            iResult = pProbe->CheckGroundMove(a_rvStart, a_rvOutApex, 0x12);
            break;
        }
        if (!IsBlocked(iResult)) {
            vGoal = a_rvGoal;
            switch (a_eMoveKind) {
            case MOVEKIND_Ground:
                iResult = pProbe->CheckGroundMove(a_rvOutApex, vGoal, 0x12);
                break;
            }
            if (!IsBlocked(iResult))
                return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AAIPathFinder::IsBlocked(TINT a_eProbeResult)
{
    switch (a_eProbeResult) {
    case 0:
    case AAIMoveProbe::PROBERESULT_PushableObject:
    case AAIMoveProbe::PROBERESULT_Object:
    case AAIMoveProbe::PROBERESULT_Wall:
    case AAIMoveProbe::PROBERESULT_NoGround:
        return TTRUE;
    case AAIMoveProbe::PROBERESULT_Clear:
        return TFALSE;
    default:
        return TTRUE;
    }
}

void AAIPathFinder::ResetComponent()
{
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped1() TSTRIPPED;
static TFLOAT UnkStripped1()
{
    return -1.0f;
}
