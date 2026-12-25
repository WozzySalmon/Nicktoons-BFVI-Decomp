// Unit 0x7F14E714-0x7F151F70: AAINetwork, the level's AI network, as in
// OpenToshi (the loader and the path search) and Nicktoons Unite! (the
// network editor's functions).
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/AAINetwork.h"
#include "game/AInvisibleEntity.h"
#include "game/ABaseEntity.h"
#include "game/APathfindingComponent.h"
#include "game/AStaticCVars.h"
#include "game/GameWorld.h"
#include "game/AGndMotorComponent.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionManager2.h"
#include "game/TResetMonitor.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/THPTimer.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPlane.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TUtil.h"

extern T2GlobalAllocator g_oGlobalAllocator;

template <> AAINetwork *TSingleton<AAINetwork>::ms_pSingleton = TNULL;

// The highest cost IsNodeReachable goes on from.
static TFLOAT s_fMaxReachCost = 10000.0f;

// FindPath gives up on paths that cost more than this times the straight
// distance.
static TFLOAT s_fMaxPathCostFactor = 3.0f;

// The cost factor of a jump link for an entity that can jump.
static TFLOAT s_fJumpCostFactor = 1.414f;

AAINetwork::AAINetwork()
    : m_uiNextNodeID(0), m_pNodeHash(TNULL), m_iLoadState(-1), m_pNodeBlock(TNULL), m_pLinkBlock(TNULL)
{
    FillAStarPool();

    m_pLinks = new T2SList<AAILink>;
    m_pNodes = new T2SList<AAINode>;
    m_iKeepArrays = 0;
}

AAINetwork::~AAINetwork()
{
    m_oAStarPool.DeleteAll();

    Clear();

    if (m_pNodeBlock)
        delete[] m_pNodeBlock;
    if (m_pLinkBlock)
        delete[] m_pLinkBlock;
    if (m_pNodeHash)
        delete m_pNodeHash;

    if (m_iKeepArrays == 0) {
        if (m_pLinks)
            delete m_pLinks;
        if (m_pNodes)
            delete m_pNodes;
    }
}

void AAINetwork::Clear()
{
    if (m_iKeepArrays == 0) {
        while (!m_pLinks->IsEmpty()) {
            TResetMonitor::ms_pSingleton->ExitOnReset(1);
            FreeLink((AAILink *)m_pLinks->PopBack());
        }

        while (!m_pNodes->IsEmpty()) {
            TResetMonitor::ms_pSingleton->ExitOnReset(1);
            FreeNode((AAINode *)m_pNodes->PopBack());
        }
    }

    m_uiNextNodeID = 0;
}

AAINode *AAINetwork::CreateNode()
{
    AAINode *pNode = new AAINode(++m_uiNextNodeID, 4);
    m_pNodes->PushBack(pNode);
    return pNode;
}

void AAINetwork::DeleteNode(AAINode *a_pNode)
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++) {
        if (it == a_pNode) {
            m_pNodes->Erase(it);
            break;
        }
    }

    AAILink *pLink;
    while ((pLink = FindLink(a_pNode)) != TNULL)
        DeleteLink(pLink);

    FreeNode(a_pNode);
}

AAINode *AAINetwork::GetClosestNode(const TVector4 &a_rvPosition, TFLOAT a_fRange, AAINode **a_ppIgnore, TINT a_iNumIgnore)
{
    AAINode *pClosest = TNULL;
    TFLOAT fClosestSq = a_fRange * a_fRange;
    TUINT uiNumNodes = 0;
    SortedNodeRef *pRefs = m_pNodeHash->VicinityHashCompare(a_rvPosition, a_fRange, uiNumNodes, MAX_NODES, 0xFF);

    // The counter is set twice: the original starts it as a copy of pClosest's
    // zero (`mr r6,r29`), which only a second set gives. Nicktoons Unite!'s
    // GetClosestNode has the same instruction and the same source.
    TUINT i = 0;
    for (i = 0; i < uiNumNodes; i++) {
        TBOOL bIgnored = TFALSE;

        if (a_iNumIgnore > 0) {
            for (TINT j = 0; j < a_iNumIgnore; j++) {
                if (pRefs[i].m_pNode == a_ppIgnore[j]) {
                    bIgnored = TTRUE;
                    break;
                }
            }
        }

        if (!bIgnored && pRefs[i].m_fDistSq < fClosestSq) {
            pClosest = pRefs[i].m_pNode;
            fClosestSq = pRefs[i].m_fDistSq;
        }
    }

    return pClosest;
}

AAINetwork::ClosestNodes &AAINetwork::GetClosestNodes2(const TVector4 &a_rvPosition, TINT a_iMaxNodes, TFLOAT a_fRange,
                                                       TUINT8 a_uiNodeMaskFlags)
{
    m_oClosestNodes.Clear();
    GetClosestNodes(a_rvPosition, m_oClosestNodes, a_iMaxNodes, a_fRange, a_uiNodeMaskFlags);
    return m_oClosestNodes;
}

void AAINetwork::GetClosestNodes(const TVector4 &a_rvPosition, ClosestNodes &a_rNodes, TINT a_iMaxNodes, TFLOAT a_fRange,
                                 TUINT8 a_uiNodeMaskFlags)
{
    TUINT uiNumNodes = 0;
    TFLOAT fRangeSq = a_fRange * a_fRange;
    TUINT i = 0;
    SortedNodeRef *pNodes = m_pNodeHash->VicinityHashCompare(a_rvPosition, a_fRange, uiNumNodes, MAX_NODES, a_uiNodeMaskFlags);

    for (; i < uiNumNodes; i++) {
        SortedNodeRef oRef;
        oRef.m_pNode = pNodes[i].m_pNode;
        oRef.m_fDistSq = pNodes[i].m_fDistSq;

        if (oRef.m_fDistSq > fRangeSq)
            continue;

        if (a_rNodes.Size() == a_iMaxNodes) {
            // Full: the farthest node goes if this one is nearer.
            TBOOL bNotUnique;
            if (a_rNodes.FindInsertionPoint(oRef, bNotUnique) != a_rNodes.End()) {
                a_rNodes.PopBack();
                a_rNodes.Push(oRef);
            }
        } else {
            a_rNodes.Push(oRef);
        }
    }
}

AAILink *AAINetwork::CreateLink(AAINode *a_pNodeA, AAINode *a_pNodeB)
{
    AAILink *pLink = FindLink(a_pNodeA, a_pNodeB);
    if (pLink)
        return pLink;

    pLink = new AAILink(a_pNodeA, a_pNodeB);
    m_pLinks->PushBack(pLink);
    a_pNodeA->AddLink(pLink);
    a_pNodeB->AddLink(pLink);
    return pLink;
}

void AAINetwork::DeleteLink(AAILink *a_pLink)
{
    T2SList<AAILink>::Iterator it = m_pLinks->Begin();
    T2SList<AAILink>::Iterator end = m_pLinks->End();
    for (; it != end; it++) {
        if (it == a_pLink) {
            a_pLink->m_pNodeA->RemoveLink(a_pLink);
            a_pLink->m_pNodeB->RemoveLink(a_pLink);
            m_pLinks->Erase(it);
            break;
        }
    }

    FreeLink(a_pLink);
}

AAILink *AAINetwork::FindLink(AAINode *a_pNodeA, AAINode *a_pNodeB)
{
    T2SList<AAILink>::Iterator it = m_pLinks->Begin();
    T2SList<AAILink>::Iterator end = m_pLinks->End();
    for (; it != end; it++) {
        if ((it->m_pNodeA == a_pNodeA && it->m_pNodeB == a_pNodeB) || (it->m_pNodeA == a_pNodeB && it->m_pNodeB == a_pNodeA))
            return it;
    }
    return TNULL;
}

AAILink *AAINetwork::FindLink(AAINode *a_pNode)
{
    T2SList<AAILink>::Iterator it = m_pLinks->Begin();
    T2SList<AAILink>::Iterator end = m_pLinks->End();
    for (; it != end; it++) {
        if (it->m_pNodeA == a_pNode || it->m_pNodeB == a_pNode)
            return it;
    }
    return TNULL;
}

// The original linker dropped this function (nothing calls it); Nicktoons
// Unite! still has it, in the same place.
AStarNode *AAINetwork::FindNodeInList(AAINode *a_pNode, T2DList<AStarNode> &a_rList)
{
    T2DList<AStarNode>::Iterator end = a_rList.End();
    T2DList<AStarNode>::Iterator it = a_rList.Begin();
    for (; it != end; it++) {
        if (it->m_pNode == a_pNode)
            return it;
    }
    return TNULL;
}

TBOOL AAINetwork::IsNodeReachable(AAINode *a_pStart, AAINode *a_pGoal, TINT a_iSegment)
{
    T2DList<AStarNode> oClosedList;
    AStarNode *pNode;
    AStarSortedList oOpenList;

    if (m_oAStarPool.IsEmpty())
        FillAStarPool();

    AStarNode *pStartNode = m_oAStarPool.PopBack();
    pStartNode->m_pNode = a_pStart;
    pStartNode->m_pParent = TNULL;
    pStartNode->m_fCost = 0.0f;
    pStartNode->m_fGuess = 0.0f;
    pStartNode->m_fTotal = 0.0f;
    a_pStart->SetFlag(AAINode::FLAG_InOpenList);
    pStartNode->m_fGuess = AStarHeuristic(pStartNode->m_pNode, a_pGoal);
    pStartNode->m_fTotal = pStartNode->m_fCost + pStartNode->m_fGuess;
    oOpenList.Push(pStartNode);
    pStartNode->m_pNode->m_pAStarNode = pStartNode;

    TBOOL bReached = TFALSE;

    while (!oOpenList.IsEmpty() && !bReached) {
        AStarNode *pCurNode = oOpenList.PopFront();
        pCurNode->m_pNode->ClearFlag(AAINode::FLAG_InOpenList);

        if (pCurNode->m_pNode->m_oLinks.Size() != 0) {
            if (pCurNode->m_pNode == a_pGoal) {
                for (AStarNode *pPathNode = pCurNode; pPathNode != TNULL; pPathNode = pPathNode->m_pParent) {
                    pPathNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList);
                    pPathNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList);
                }

                m_oAStarPool.PushBack(pCurNode);
                pCurNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList);
                pCurNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList);

                while (!oClosedList.IsEmpty()) {
                    pNode = oClosedList.PopBack();
                    pNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList);
                    pNode->m_pNode->ClearFlag(AAINode::FLAG_InOpenList);
                    m_oAStarPool.PushBack(pNode);
                }

                while (!oOpenList.IsEmpty()) {
                    pNode = oOpenList.PopBack();
                    pNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList);
                    pNode->m_pNode->ClearFlag(AAINode::FLAG_InOpenList);
                    m_oAStarPool.PushBack(pNode);
                }

                return TTRUE;
            }

            T2DynamicVector<AAILink *> &rLinks = pCurNode->m_pNode->m_oLinks;
            T2DynamicVector<AAILink *>::Iterator itEnd = rLinks.End();
            T2DynamicVector<AAILink *>::Iterator it = rLinks.Begin();

            for (; it != itEnd; ++it) {
                AAINode *pOtherNode = it.Value()->GetOtherNode(pCurNode->m_pNode);

                if (pOtherNode->m_uiSegmentID == a_iSegment) {
                    bReached = TTRUE;
                    break;
                }

                TFLOAT fCost = pCurNode->m_fCost;
                if (fCost > s_fMaxReachCost)
                    continue;

                AStarNode *pOpenNode;
                if (pOtherNode->IsFlagged(AAINode::FLAG_InOpenList)) {
                    pOpenNode = pOtherNode->m_pAStarNode;
                    if (pOpenNode->m_fCost <= fCost)
                        continue;
                } else {
                    pOpenNode = TNULL;
                }

                AStarNode *pClosedNode;
                if (pOtherNode->IsFlagged(AAINode::FLAG_InClosedList)) {
                    pClosedNode = pOtherNode->m_pAStarNode;
                    if (pClosedNode->m_fCost <= fCost)
                        continue;
                } else {
                    pClosedNode = TNULL;
                }

                AStarNode *pComparisonNode;

                if (pOpenNode) {
                    pComparisonNode = pOpenNode;
                    pComparisonNode->m_pParent = pCurNode;
                } else if (pClosedNode) {
                    // Reopened
                    pComparisonNode = pClosedNode;
                    pComparisonNode->m_pParent = pCurNode;
                    pClosedNode->Remove();
                    pComparisonNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList);
                } else {
                    if (m_oAStarPool.IsEmpty())
                        FillAStarPool();

                    pComparisonNode = m_oAStarPool.PopBack();
                    pComparisonNode->m_pNode = it.Value()->GetOtherNode(pCurNode->m_pNode);
                    pComparisonNode->m_pParent = pCurNode;
                    pComparisonNode->m_fCost = 0.0f;
                    pComparisonNode->m_fGuess = 0.0f;
                    pComparisonNode->m_fTotal = 0.0f;
                }

                pComparisonNode->m_fCost = fCost;
                pComparisonNode->m_fGuess = AStarHeuristic(pComparisonNode->m_pNode, a_pGoal);
                pComparisonNode->m_fTotal = pComparisonNode->m_fCost + pComparisonNode->m_fGuess;

                if (pOpenNode == TNULL) {
                    oOpenList.Push(pComparisonNode);
                    pComparisonNode->m_pNode->SetFlag(AAINode::FLAG_InOpenList);
                    pComparisonNode->m_pNode->m_pAStarNode = pComparisonNode;
                }
            }
        }

        oClosedList.PushBack(pCurNode);
        pCurNode->m_pNode->SetFlag(AAINode::FLAG_InClosedList);
        pCurNode->m_pNode->m_pAStarNode = pCurNode;
    }

    while (!oClosedList.IsEmpty()) {
        pNode = oClosedList.PopBack();
        pNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList | AAINode::FLAG_InOpenList);
        pNode->m_pNode->ClearFlag(AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    while (!oOpenList.IsEmpty()) {
        pNode = oOpenList.PopBack();
        pNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList);
        pNode->m_pNode->ClearFlag(AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    return bReached;
}

AAINode **AAINetwork::FindPath(AAINode *a_pStart, AAINode *a_pGoal, ABaseEntity *a_pEntity, TINT &a_rPathLength,
                               TINT a_iStaleFlags, TINT a_iUnused, TFLOAT *a_pCost)
{
    a_rPathLength = 0;

    if (a_pStart->m_uiSegmentID != a_pGoal->m_uiSegmentID)
        return TNULL;

    if (a_pStart == a_pGoal) {
        AAINode **ppPath = m_apPath;
        ppPath[0] = a_pGoal;
        a_rPathLength = 1;
        if (a_pCost)
            *a_pCost = 0.0f;
        return ppPath;
    }

    TFLOAT fMaxCost = TVector4::Distance(a_pStart->m_vPosition, a_pGoal->m_vPosition) * s_fMaxPathCostFactor;
    T2DList<AStarNode> oClosedList;
    AStarNode *pNode;
    AStarSortedList oOpenList;

    if (m_oAStarPool.IsEmpty())
        FillAStarPool();

    AStarNode *pStartNode = m_oAStarPool.PopBack();
    pStartNode->m_pNode = a_pStart;
    pStartNode->m_pParent = TNULL;
    pStartNode->m_fCost = 0.0f;
    pStartNode->m_fGuess = 0.0f;
    pStartNode->m_fTotal = 0.0f;
    a_pStart->SetFlag(AAINode::FLAG_InOpenList);
    pStartNode->m_fGuess = AStarHeuristic(pStartNode->m_pNode, a_pGoal);
    pStartNode->m_fTotal = pStartNode->m_fCost + pStartNode->m_fGuess;
    oOpenList.Push(pStartNode);
    pStartNode->m_pNode->m_pAStarNode = pStartNode;

    T2DynamicVector<AAILink *>::Iterator itEnd;
    T2DynamicVector<AAILink *>::Iterator it;

    while (!oOpenList.IsEmpty()) {
        AStarNode *pCurNode = oOpenList.PopFront();
        pCurNode->m_pNode->ClearFlag(AAINode::FLAG_InOpenList);

        if (pCurNode->m_pNode->m_oLinks.Size() == 0) {
            oClosedList.PushBack(pCurNode);
            pCurNode->m_pNode->SetFlag(AAINode::FLAG_InClosedList);
            pCurNode->m_pNode->m_pAStarNode = pCurNode;
            continue;
        }

        if (pCurNode->m_pNode == a_pGoal) {
            if (a_pCost)
                *a_pCost = pCurNode->m_pParent->m_fTotal;

            for (AStarNode *pPathNode = pCurNode; pPathNode != TNULL; pPathNode = pPathNode->m_pParent) {
                pPathNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList | AAINode::FLAG_InOpenList);
                m_apPath[a_rPathLength++] = pPathNode->m_pNode;
            }

            m_oAStarPool.PushBack(pCurNode);
            pCurNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList | AAINode::FLAG_InOpenList);

            while (!oClosedList.IsEmpty()) {
                pNode = oClosedList.PopBack();
                pNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList | AAINode::FLAG_InOpenList);
                m_oAStarPool.PushBack(pNode);
            }

            while (!oOpenList.IsEmpty()) {
                pNode = oOpenList.PopBack();
                pNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList | AAINode::FLAG_InOpenList);
                m_oAStarPool.PushBack(pNode);
            }

            return m_apPath;
        }

        T2DynamicVector<AAILink *> &rLinks = pCurNode->m_pNode->m_oLinks;
        itEnd = rLinks.End();
        it = rLinks.Begin();

        for (; it != itEnd; ++it) {
            AAINode *pOtherNode = it.Value()->GetOtherNode(pCurNode->m_pNode);

            TFLOAT fCost = pCurNode->m_fCost + MoveCost(pCurNode->m_pNode, pOtherNode, a_pEntity, a_iStaleFlags);
            if (fCost > fMaxCost)
                continue;

            AStarNode *pOpenNode;
            if (pOtherNode->IsFlagged(AAINode::FLAG_InOpenList)) {
                pOpenNode = pOtherNode->m_pAStarNode;
                if (pOpenNode && pOpenNode->m_fCost <= fCost)
                    continue;
            } else {
                pOpenNode = TNULL;
            }

            AStarNode *pClosedNode;
            if (pOtherNode->IsFlagged(AAINode::FLAG_InClosedList)) {
                pClosedNode = pOtherNode->m_pAStarNode;
                if (pClosedNode && pClosedNode->m_fCost <= fCost)
                    continue;
            } else {
                pClosedNode = TNULL;
            }

            AStarNode *pComparisonNode;

            if (pOpenNode) {
                pComparisonNode = pOpenNode;
                pComparisonNode->m_pParent = pCurNode;
            } else if (pClosedNode) {
                // Reopened
                pComparisonNode = pClosedNode;
                pComparisonNode->m_pParent = pCurNode;
                pClosedNode->Remove();
                pComparisonNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList);
            } else {
                if (m_oAStarPool.IsEmpty())
                    FillAStarPool();

                pComparisonNode = m_oAStarPool.PopBack();
                pComparisonNode->m_pNode = it.Value()->GetOtherNode(pCurNode->m_pNode);
                pComparisonNode->m_pParent = pCurNode;
                pComparisonNode->m_fCost = 0.0f;
                pComparisonNode->m_fGuess = 0.0f;
                pComparisonNode->m_fTotal = 0.0f;
            }

            pComparisonNode->m_fCost = fCost;
            pComparisonNode->m_fGuess = AStarHeuristic(pComparisonNode->m_pNode, a_pGoal);
            pComparisonNode->m_fTotal = pComparisonNode->m_fCost + pComparisonNode->m_fGuess;

            if (pOpenNode == TNULL) {
                oOpenList.Push(pComparisonNode);
                pComparisonNode->m_pNode->SetFlag(AAINode::FLAG_InOpenList);
                pComparisonNode->m_pNode->m_pAStarNode = pComparisonNode;
            }
        }

        oClosedList.PushBack(pCurNode);
        pCurNode->m_pNode->SetFlag(AAINode::FLAG_InClosedList);
        pCurNode->m_pNode->m_pAStarNode = pCurNode;
    }

    while (!oClosedList.IsEmpty()) {
        pNode = oClosedList.PopBack();
        pNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList | AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    while (!oOpenList.IsEmpty()) {
        pNode = oOpenList.PopBack();
        pNode->m_pNode->ClearFlag(AAINode::FLAG_InClosedList | AAINode::FLAG_InOpenList);
        m_oAStarPool.PushBack(pNode);
    }

    return TNULL;
}

TFLOAT AAINetwork::AStarHeuristic(AAINode *a_pNode, AAINode *a_pGoal)
{
    return TVector4::Distance(a_pNode->m_vPosition, a_pGoal->m_vPosition);
}

TFLOAT AAINetwork::MoveCost(AAINode *a_pFrom, AAINode *a_pTo, ABaseEntity *a_pEntity, TINT a_iStaleFlags)
{
    TFLOAT fCost = TVector4::Distance(a_pFrom->m_vPosition, a_pTo->m_vPosition);
    AAILink *pLink = a_pFrom->GetLinkTo(a_pTo);

    if (a_pEntity && pLink->m_uiMoveType == AAILink::MOVETYPE_Jump) {
        if (!a_pEntity->GetPathfinding()->IsFlagged(APathfindingComponent::FLAG_Jump))
            fCost += 10000.0f;
        else
            fCost *= s_fJumpCostFactor;
    }

    if (pLink->IsFlagged(0x10) || !(a_iStaleFlags & pLink->GetFlags()) || pLink->IsStale())
        fCost += 10000.0f;

    return fCost;
}

void AAINetwork::InitLoad()
{
    m_iLoadState = LOADSTATE_Alloc;
    TResetMonitor::ms_pSingleton->ExitOnReset(1);
    Clear();

    if (m_pNodeHash)
        delete m_pNodeHash;
    m_pNodeHash = TNULL;

    m_iLoadNode = 0;
    m_iLoadLink = 0;
    m_ppLoadNodes = new AAINode *[MAX_FILE_NODES];
    TUtil::MemClear(m_ppLoadNodes, MAX_FILE_NODES * sizeof(AAINode *));
}

TBOOL AAINetwork::Load(TTRB *a_pTRB)
{
    Header *pHeader = (Header *)a_pTRB->GetSymbolAddress("Header");
    TUINT32 uiVersion = pHeader->m_uiVersion;

    THPTimer oTimer;
    oTimer.Reset();
    oTimer.Update();
    TFLOAT fElapsed = 0.0f;

    switch (m_iLoadState) {
    case LOADSTATE_Alloc:
        m_pNodeBlock = new AAINode[pHeader->m_iNumNodes];
        m_pLinkBlock = new AAILink[pHeader->m_iNumLinks];
        m_iLoadState = LOADSTATE_Nodes;
        break;
    case LOADSTATE_Nodes:
        do {
            TINT iEnd = m_iLoadNode + 1;
            if (iEnd >= pHeader->m_iNumNodes)
                iEnd = pHeader->m_iNumNodes;
            LoadNodes(pHeader->m_pNodes, pHeader->m_iNumNodes, m_ppLoadNodes, MAX_FILE_NODES, uiVersion, m_iLoadNode, iEnd);

            if (++m_iLoadNode >= pHeader->m_iNumNodes) {
                m_iLoadState = LOADSTATE_Links;
                break;
            }

            oTimer.Update();
            fElapsed += oTimer.GetDelta();
        } while (fElapsed + oTimer.GetDelta() < 0.015f);
        break;
    case LOADSTATE_Links:
        do {
            TINT iEnd = m_iLoadLink + 1;
            if (iEnd >= pHeader->m_iNumLinks)
                iEnd = pHeader->m_iNumLinks;
            LoadLinks(pHeader->m_pLinks, pHeader->m_iNumLinks, m_ppLoadNodes, MAX_FILE_NODES, uiVersion, m_iLoadLink, iEnd);

            if (++m_iLoadLink >= pHeader->m_iNumLinks) {
                m_iLoadState = LOADSTATE_CreateHash;
                if (m_ppLoadNodes)
                    delete[] m_ppLoadNodes;
                m_ppLoadNodes = TNULL;
                break;
            }

            oTimer.Update();
            fElapsed += oTimer.GetDelta();
        } while (fElapsed + oTimer.GetDelta() < 0.015f);
        break;
    case LOADSTATE_CreateHash: {
        TFLOAT fMin = -2000.0f;
        TFLOAT fMax = 2000.0f;
        m_pNodeHash = new AAINodeHash(fMin, fMin, fMax, fMax, 32, 32);
        m_itHash = m_pNodes->Begin();
        m_iLoadState = LOADSTATE_HashNodes;
        break;
    }
    case LOADSTATE_HashNodes: {
        // Not used.
        T2SList<AAINode>::Iterator itEnd = TNULL;
        while (m_itHash != m_pNodes->End()) {
            AAINode *pNode = m_itHash;
            m_pNodeHash->Hash(pNode);

            // Version 0 files have the meaning of flag 8 the other way round.
            if (uiVersion == 0) {
                if (!pNode->IsFlagged(8))
                    pNode->SetFlag(8);
                else
                    pNode->ClearFlag(8);
            }

            oTimer.Update();
            fElapsed += oTimer.GetDelta();
            if (fElapsed + oTimer.GetDelta() >= 0.015f)
                return TFALSE;
            m_itHash++;
        }

        m_iLoadState = LOADSTATE_Done;
        break;
    }
    case LOADSTATE_Done:
    default:
        return TTRUE;
    }

    return TFALSE;
}

void AAINetwork::LoadLinks(LinkData *a_pLinks, TINT a_iCount, AAINode **a_ppNodes, TINT a_iMaxNodes, TUINT32 a_uiVersion,
                           TINT a_iStart, TINT a_iEnd)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        if (i == 5000)
            TResetMonitor::ms_pSingleton->ExitOnReset(1);

        AAINode *pNodeA = a_ppNodes[a_pLinks[i].m_iNodeA];
        AAINode *pNodeB = a_ppNodes[a_pLinks[i].m_iNodeB];
        AAILink *pLink = &m_pLinkBlock[i];
        pLink->Create(pNodeA, pNodeB, a_pLinks[i].m_uiMoveType);
        pLink->m_uiFlags = a_pLinks[i].m_uiFlags;
        pLink->SetFlag(AAILink::FLAG_InBlock);

        pNodeA->AddLink(pLink);
        pNodeB->AddLink(pLink);
        m_pLinks->PushBack(pLink);
    }
}

void AAINetwork::LoadNodes(NodeData *a_pNodes, TINT a_iCount, AAINode **a_ppNodes, TINT a_iMaxNodes, TUINT32 a_uiVersion,
                           TINT a_iStart, TINT a_iEnd)
{
    TUINT16 uiVersion = a_uiVersion >> 16;
    TUINT8 uiFlags = a_uiVersion;

    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 vPosition(a_pNodes[i].m_fX, a_pNodes[i].m_fY, a_pNodes[i].m_fZ, a_pNodes[i].m_fW);
        TUINT32 uiID = a_pNodes[i].m_uiID;
        TUINT32 uiNodeFlags = a_pNodes[i].m_uiFlags;
        TUINT8 uiNumLinks = 16;

        if ((uiVersion == 1 && uiFlags != 0) || uiVersion > 1)
            uiNumLinks = a_pNodes[i].m_uiNumLinks;

        AAINode *pNode = &m_pNodeBlock[i];
        pNode->Create(uiID, uiNumLinks);
        pNode->m_uiFlags = uiNodeFlags;
        pNode->ClearFlag(0x80);
        pNode->m_vPosition = vPosition;
        pNode->m_uiSegmentID = a_pNodes[i].m_uiSegmentID;
        pNode->SetFlag(AAINode::FLAG_InBlock);
        m_pNodes->PushBack(pNode);

        if (uiID > m_uiNextNodeID)
            m_uiNextNodeID = uiID + 1;

        a_ppNodes[pNode->m_uiID] = pNode;
    }
}

void AAINetwork::Unk7F150830(TFLOAT a_fDeltaTime)
{
}

void AAINetwork::DeleteFlaggedLinks()
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++)
        DeleteFlaggedNodeLinks(it);
}

void AAINetwork::DeleteAllLinks()
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++)
        DeleteNodeLinks(it);
}

// The entity the link builder probes the world with.
class AAINetworkProbeEntity : public AInvisibleEntity {
public:
    // Moves like the player.
    void LoadPlayerData() TSTRIPPED;

    AAINetworkProbeEntity() TSTRIPPED;
    virtual ~AAINetworkProbeEntity();
    virtual APathfindingComponent *GetPathfinding();

    AAIMoveProbe *m_pMoveProbe;            // 0xA0
    APathfindingComponent *m_pPathfinding; // 0xA4
    AGndMotorComponent *m_pMotor;                // 0xA8
    TINT m_iUnusedAC;                         // 0xAC: not set or read here
};

inline void AAINetworkProbeEntity::LoadPlayerData()
{
    TString8 strPath("data/entities/Players/data.trb");
    TTRB *pTRB = new TTRB;
    if (pTRB->Load(strPath.m_pBuffer, 0) != TTRB::ERROR_OK) {
        if (pTRB)
            delete pTRB;
        return;
    }

    TFLOAT *pMain = (TFLOAT *)pTRB->GetSymbolAddress("Main");
    m_pPathfinding->SetFlag(APathfindingComponent::FLAG_Jump);
    m_pPathfinding->SetFlag(APathfindingComponent::FLAG_DoubleJump);
    m_pPathfinding->m_fJumpSpeed = pMain[9];
    m_pMotor->m_fSpeed = pMain[4];
    if (pTRB)
        delete pTRB;
}

inline AAINetworkProbeEntity::AAINetworkProbeEntity()
{
    AInvisibleEntity::SetBBox(TVector4(0.15f, 0.6f, 0.15f, 1.0f));
    m_pMoveProbe = new AAIMoveProbe(this);
    m_pMotor = new AGndMotorComponent(this);
    m_pPathfinding = new APathfindingComponent(this, m_pMotor);
    LoadPlayerData();
}

inline AAINetworkProbeEntity::~AAINetworkProbeEntity()
{
    if (m_pMoveProbe)
        delete m_pMoveProbe;
    if (m_pMotor)
        delete m_pMotor;
    if (m_pPathfinding)
        delete m_pPathfinding;
}

inline APathfindingComponent *AAINetworkProbeEntity::GetPathfinding()
{
    return m_pPathfinding;
}

// cos(50 degrees), read from .sdata2 and negated at run time.
extern const TFLOAT g_fGroundCos;

// The link builder's ground search: only floors flatter than 50 degrees.
class AAINetworkGroundFilter : public ACollisionFunctor {
public:
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal) { return a_rcNormal.y < -g_fGroundCos; }
};

void AAINetwork::BuildLinks()
{
    if (m_pNodes->IsEmpty())
        return;

    AAINetworkProbeEntity *pEntity = new AAINetworkProbeEntity;
    AEntityFactory::ms_pSingleton->AddEntity((ABaseEntity *)pEntity);

    {
        T2SList<AAINode>::Iterator it = m_pNodes->Begin();
        T2SList<AAINode>::Iterator end = m_pNodes->End();
        for (; it != end; it++)
            DeleteFlaggedNodeLinks(it);
    }

    TINT iCount = 0;
    TINT iNumNodes = m_pNodes->Size();
    NodeArray oNearby;
    oNearby.m_iMaxNodes = m_pNodes->Size();
    oNearby.m_ppNodes = new AAINode *[oNearby.m_iMaxNodes];

    AAINetworkGroundFilter oFilter;
    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;

    {
        T2SList<AAINode>::Iterator it = m_pNodes->Begin();
        T2SList<AAINode>::Iterator end = m_pNodes->End();
        for (; it != end; it++) {
            AAINode *pNode = it;
            oNearby.m_iNumNodes = 0;

            if (pNode->IsFlagged(0x10))
                continue;

            // Only the nodes the probe entity can stand at.
            TVector4 vPosition = pNode->m_vPosition;
            vPosition.y -= pEntity->GetHalfSize().y;
            if (pWorld->CollideAABB(vPosition, pEntity->GetHalfSize(), pEntity->GetCollisionObject(), &oFilter, 8, pEntity->m_iCollisionMask,
                                    0x27) != TNULL)
                continue;

            iCount++;
            GetNearbyNodes(pNode, &oNearby);
            LinkNearbyNodes(pNode, &oNearby, pEntity);
            if (iCount > 40)
                iCount = 0;
        }
    }

    DeleteLooseNodes();
    AssignSegments();

    {
        T2SList<AAINode>::Iterator it = m_pNodes->Begin();
        T2SList<AAINode>::Iterator end = m_pNodes->End();
        for (; it != end; it++)
            DeleteUnneededLinks(it);
    }

    AEntityFactory::ms_pSingleton->RemoveEntity((ABaseEntity *)pEntity);

    if (pEntity)
        delete pEntity;
    if (oNearby.m_ppNodes)
        delete[] oNearby.m_ppNodes;
}

void AAINetwork::DeleteUnneededLinks(AAINode *a_pNode)
{
    T2DynamicVector<AAINode *> oUnused(&g_oGlobalAllocator, 0x20, 0);

    T2DynamicVector<AAILink *> &rLinks = a_pNode->m_oLinks;
    TINT i = 0;
    while (i < rLinks.Size()) {
        AAILink *pLink = rLinks.At(i);
        i++;
        AAINode *pOther = pLink->GetOtherNode(a_pNode);

        // The path's cost with the link, then without it.
        TINT iPathLength;
        TFLOAT fCost;
        TFLOAT fOtherCost;
        pLink->SetStale(0.0f);
        oUnused.Clear();
        FindPath(a_pNode, pOther, TNULL, iPathLength, 6, 0, &fCost);

        pLink->SetStale(4.0f);
        fOtherCost = 0.0f;
        oUnused.Clear();
        TBOOL bFound = FindPath(a_pNode, pOther, TNULL, iPathLength, 6, 0, &fOtherCost) != TNULL;

        if (bFound && fCost * AStaticCVars::cvOptimiseLinksTolerance.GetFloat() > fOtherCost) {
            pLink->SetStale(0.0f);
            DeleteLink(pLink);
        } else {
            pLink->SetStale(0.0f);
        }
    }
}

// AssignSegments looks for nodes around a node at most this many...
static TINT s_iSegmentMaxNodes = 200;
// ...this far around each of 17 points (the node, then two rings of 8).
static TFLOAT s_fSegmentRange = 30.0f;

void AAINetwork::AssignSegments()
{
    if ((TINT)m_pNodes->Size() <= 0)
        return;

    T2DList<SegmentEntry> oOpen;
    T2DList<SegmentEntry> oClosed;
    SegmentEntry *pEntry;

    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++) {
        pEntry = new SegmentEntry;
        AAINode *pNode = it;
        pEntry->m_pNode = pNode;
        pNode->SetSegmentID(0xFE);
        oOpen.PushBack(pEntry);
    }

    // The first node starts segment 0.
    pEntry = oOpen.PopBack();
    pEntry->m_pNode->SetSegmentID(0);
    oClosed.PushBack(pEntry);

    T2DList<SegmentEntry>::Iterator itClosed;
    T2DList<SegmentEntry>::Iterator itClosedEnd;
    T2DynamicVector<AAINode *> oUnused(&g_oGlobalAllocator, 0x40, 0x40);
    TINT iNumNodes = m_pNodes->Size();
    TINT iCount = 0;
    TUINT8 uiNextSegment = 1;
    ClosestNodes oNearNodes;

    while (!oOpen.IsEmpty()) {
        pEntry = oOpen.PopBack();
        TBOOL bFound = TFALSE;

        // The node, then 8 points at twice the range around it, then 8 at
        // four times.
        static TVector4 s_aOffsets[17] = {
            TVector4(0.0f, 0.0f, 0.0f, 1.0f),   TVector4(1.0f, 0.0f, 0.0f, 1.0f),
            TVector4(-1.0f, 0.0f, 0.0f, 1.0f),  TVector4(0.0f, 0.0f, 1.0f, 1.0f),
            TVector4(0.0f, 0.0f, -1.0f, 1.0f),  TVector4(1.0f, 0.0f, 1.0f, 1.0f),
            TVector4(-1.0f, 0.0f, 1.0f, 1.0f),  TVector4(1.0f, 0.0f, -1.0f, 1.0f),
            TVector4(-1.0f, 0.0f, -1.0f, 1.0f), TVector4(2.0f, 0.0f, 0.0f, 1.0f),
            TVector4(-2.0f, 0.0f, 0.0f, 1.0f),  TVector4(0.0f, 0.0f, 2.0f, 1.0f),
            TVector4(0.0f, 0.0f, -2.0f, 1.0f),  TVector4(2.0f, 0.0f, 2.0f, 1.0f),
            TVector4(-2.0f, 0.0f, 2.0f, 1.0f),  TVector4(2.0f, 0.0f, -2.0f, 1.0f),
            TVector4(-2.0f, 0.0f, -2.0f, 1.0f),
        };

        // Joins the segment of a nearby node it can reach...
        for (TINT i = 0; i <= 16; i++) {
            oNearNodes.Clear();
            AAINode *pNode = pEntry->m_pNode;
            const TVector4 &rPosition = pNode->m_vPosition;
            TVector4 vSearch = rPosition + s_aOffsets[i] * s_fSegmentRange * 2.0f;
            GetClosestNodes(vSearch, oNearNodes, s_iSegmentMaxNodes, s_fSegmentRange, 0xFF);

            for (TINT j = 0; j < oNearNodes.Size(); j++) {
                AAINode *pOther = oNearNodes.At(j).m_pNode;
                if (pOther->m_uiSegmentID != 0xFE &&
                    IsNodeReachable(pEntry->m_pNode, pOther, pOther->m_uiSegmentID)) {
                    pEntry->m_pNode->SetSegmentID(pOther->m_uiSegmentID);
                    bFound = TTRUE;
                    break;
                }
            }
            if (bFound)
                break;
        }

        // ...or of any node done so far, or else starts a new one.
        if (!bFound) {
            itClosed = oClosed.Begin();
            itClosedEnd = oClosed.End();
            for (; itClosed != itClosedEnd; ++itClosed) {
                AAINode *pOther = itClosed->m_pNode;
                if (IsNodeReachable(pEntry->m_pNode, pOther, pOther->m_uiSegmentID)) {
                    pEntry->m_pNode->SetSegmentID(pOther->m_uiSegmentID);
                    bFound = TTRUE;
                    break;
                }
            }

            if (!bFound) {
                // Too many segments.
                if (uiNextSegment > 0xFD)
                    return;
                pEntry->m_pNode->SetSegmentID(uiNextSegment++);
            }
        }

        oClosed.PushBack(pEntry);
        if (++iCount > 40)
            iCount = 0;
    }

    oClosed.DeleteAll();
    oOpen.DeleteAll();
}

void AAINetwork::DeleteNodeLinks(AAINode *a_pNode)
{
    T2DynamicVector<AAILink *> &rLinks = a_pNode->m_oLinks;
    // The original builds this iterator and doesn't use it.
    T2DynamicVector<AAILink *>::Iterator it = rLinks.Begin();

    while (!rLinks.IsEmpty()) {
        AAILink *pLink = rLinks.Back();
        rLinks.PopBack();
        DeleteLink(pLink);
    }
}

void AAINetwork::DeleteFlaggedNodeLinks(AAINode *a_pNode)
{
    T2DynamicVector<AAILink *> &rLinks = a_pNode->m_oLinks;

    if (!rLinks.IsEmpty()) {
        // The original builds these two iterators and doesn't use them.
        T2DynamicVector<AAILink *>::Iterator it = rLinks.Begin();
        T2DynamicVector<AAILink *>::Iterator itEnd;

        for (TINT i = 0; i < rLinks.Size(); i++) {
            AAILink *pLink = rLinks.At(i);
            if (pLink->IsFlagged(1)) {
                DeleteLink(pLink);
                i--;
            }
        }
    }
}

void AAINetwork::GetNearbyNodes(AAINode *a_pNode, NodeArray *a_pNearby)
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator end = m_pNodes->End();
    for (; it != end; it++) {
        AAINode *pNode = it;

        if (pNode == a_pNode || pNode->IsFlagged(0x10))
            continue;
        if (TVector4::DistanceSq(pNode->m_vPosition, a_pNode->m_vPosition) > 100.0f)
            continue;
        if (a_pNode->GetLinkTo(pNode) != TNULL)
            continue;

        a_pNearby->m_ppNodes[a_pNearby->m_iNumNodes++] = pNode;
    }
}

void AAINetwork::DeleteLooseNodes()
{
    T2SList<AAINode>::Iterator it = m_pNodes->Begin();
    T2SList<AAINode>::Iterator itNode = TNULL;

    while (it != m_pNodes->End()) {
        itNode = it;
        AAINode *pNode = it;
        it++;

        if (pNode->m_oLinks.IsEmpty()) {
            m_pNodes->Erase(itNode);
            FreeNode(pNode);
        }

        if (pNode->m_oLinks.Size() == 1) {
            AAINode *pOther = pNode->m_oLinks.Begin().Value()->GetOtherNode(pNode);
            if (pOther->m_oLinks.Size() == 1)
                DeleteNode(pNode);
        }
    }
}

// The longest walk to link, squared (read from .sdata2).
extern const TFLOAT g_fMaxWalkSq;

void AAINetwork::LinkNearbyNodes(AAINode *a_pNode, NodeArray *a_pNearby, AInvisibleEntity *a_pProbeEntity)
{
    AAIMoveProbe *pProbe = ((AAINetworkProbeEntity *)a_pProbeEntity)->m_pMoveProbe;
    TVector4 vToOther;
    TVector4 vToNode;

    for (TINT i = 0; i < a_pNearby->m_iNumNodes; i++) {
        AAINode *pOther = a_pNearby->m_ppNodes[i];
        const TVector4 &rOtherPosition = pOther->m_vPosition;
        vToOther = rOtherPosition;
        const TVector4 &rNodePosition = a_pNode->m_vPosition;
        vToNode = rNodePosition;
        TFLOAT fDistanceSq = TVector4::DistanceSq(vToOther, vToNode);

        if (pProbe->CheckGroundMove(rNodePosition, vToOther, 2) == 5 &&
            pProbe->CheckGroundMove(rOtherPosition, vToNode, 2) == 5) {
            if (fDistanceSq > g_fMaxWalkSq)
                continue;
            TFLOAT fRise1 = vToOther.y - rOtherPosition.y;
            TFLOAT fRise2 = vToNode.y - rOtherPosition.y;
            if (TMath::Abs(fRise1) > a_pProbeEntity->GetHalfSize().y * 2.0f)
                continue;
            if (TMath::Abs(fRise2) > a_pProbeEntity->GetHalfSize().y * 2.0f)
                continue;
            AAILink *pLink = CreateLink(a_pNode, pOther);
            pLink->SetFlag(7);
        } else if (pProbe->CheckJumpMove(a_pNode->m_vPosition, pOther->m_vPosition, 2) == 5 &&
                   pProbe->CheckJumpMove(pOther->m_vPosition, a_pNode->m_vPosition, 2) == 5) {
            AAILink *pLink = CreateLink(a_pNode, pOther);
            pLink->SetMoveType(AAILink::MOVETYPE_Jump);
            pLink->SetFlag(7);
        }
    }
}

void AAINetwork::FreeNode(AAINode *a_pNode)
{
    if (!a_pNode->IsFlagged(AAINode::FLAG_InBlock)) {
        if (a_pNode)
            delete a_pNode;
    } else {
        AAINodeHash::GetSingleton()->Release(a_pNode);
    }
}

void AAINetwork::FreeLink(AAILink *a_pLink)
{
    if (!a_pLink->IsFlagged(AAILink::FLAG_InBlock)) {
        if (a_pLink)
            delete a_pLink;
    }
}

// PlaceNodes' limits: the shortest edge (squared) and the biggest area.
static TFLOAT s_fMinEdgeSq = 0.25f;
static TFLOAT s_fMaxArea = 4.0f;

// The distance within which a node stops PlaceNodes placing another (read
// from .sdata2).
extern const TFLOAT g_fPlaceNodeRange;

extern "C" TFLOAT __ieee754_sqrtf(TFLOAT a_fValue); // sqrtf

// The original linker dropped this function (nothing calls it any more), but
// its constants and the two limits above are left; Nicktoons Unite! still has
// it. The name is not known.
void AAINetwork::PlaceNodes(TVector3 **a_ppVertices, const TMatrix44 &a_rcTransform, TBOOL a_bSplit)
{
    // Only floors.
    TPlane oPlane;
    oPlane.Set(*a_ppVertices[0], *a_ppVertices[1], *a_ppVertices[2]);
    TVector4 vNormal;
    vNormal.AsVector3() = oPlane.m_Normal;
    TVector4 vWorldNormal;
    TMatrix44::RotateVector(vWorldNormal, a_rcTransform, vNormal);
    if (vWorldNormal.y > -g_fGroundCos)
        return;

    if (TVector3::DistanceSq(*a_ppVertices[0], *a_ppVertices[1]) <= s_fMinEdgeSq)
        return;
    if (TVector3::DistanceSq(*a_ppVertices[1], *a_ppVertices[2]) <= s_fMinEdgeSq)
        return;
    if (TVector3::DistanceSq(*a_ppVertices[2], *a_ppVertices[0]) <= s_fMinEdgeSq)
        return;

    // Heron's formula.
    TFLOAT fA = TVector3::Distance(*a_ppVertices[0], *a_ppVertices[1]);
    TFLOAT fB = TVector3::Distance(*a_ppVertices[1], *a_ppVertices[2]);
    TFLOAT fC = TVector3::Distance(*a_ppVertices[2], *a_ppVertices[0]);
    TFLOAT fS = (fA + fB + fC) * 0.5f;
    TFLOAT fArea = __ieee754_sqrtf(fS * (fS - fA) * (fS - fB) * (fS - fC));

    const TFLOAT fThird = 1.0f / 3.0f;
    if (fArea > s_fMaxArea) {
        // Too big: the three triangles around its middle instead.
        TVector3 vMiddle(0.0f, 0.0f, 0.0f);
        for (TINT i = 0; i < 3; i++)
            vMiddle += *a_ppVertices[i];
        vMiddle.x *= fThird;
        vMiddle.y *= fThird;
        vMiddle.z *= fThird;

        TVector3 *apPart[3];
        apPart[2] = &vMiddle;
        apPart[0] = a_ppVertices[0];
        apPart[1] = a_ppVertices[1];
        PlaceNodes(apPart, a_rcTransform, TTRUE);
        apPart[0] = a_ppVertices[1];
        apPart[1] = a_ppVertices[2];
        PlaceNodes(apPart, a_rcTransform, TTRUE);
        apPart[0] = a_ppVertices[2];
        apPart[1] = a_ppVertices[0];
        PlaceNodes(apPart, a_rcTransform, TTRUE);
    } else {
        // A node in the middle, unless there is one near.
        TVector3 avWorld[3];
        TVector4 vMiddle(0.0f, 0.0f, 0.0f, 1.0f);
        for (TINT i = 0; i < 3; i++) {
            TMatrix44::RotateVector(avWorld[i], a_rcTransform, *a_ppVertices[i]);
            vMiddle.AsVector3() += avWorld[i];
        }
        vMiddle *= fThird;

        if (GetClosestNode(vMiddle, g_fPlaceNodeRange, TNULL, 0) == TNULL) {
            AAINode *pNode = CreateNode();
            pNode->m_vPosition = vMiddle;
            pNode->SetFlag(2);
            AAINodeHash::GetSingleton()->Hash(pNode);
        }
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constants
// are left; Nicktoons Unite!'s file ends with the same two.
static TSTRIPPED TFLOAT AAINetwork_Stripped(TBOOL a_bFar)
{
    return a_bFar ? -100000.0f : -1.0f;
}
