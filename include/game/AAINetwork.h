#ifndef GAME_AAINETWORK_H
#define GAME_AAINETWORK_H

#include "game/AAINode.h"
#include "toshi/T2DList.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2SList.h"
#include "toshi/T2SortedList.h"
#include "toshi/T2SortedVector.h"
#include "toshi/T2Vector.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class AInvisibleEntity;
class TMatrix44;
class TTRB;

// An entry of the open and closed lists of AAINetwork's path searches (0x1C
// bytes, kept in a pool).
// The empty destructor makes the pool's DeleteAll test each entry for TNULL.
struct AStarNode : public T2DList<AStarNode>::Node {
    ~AStarNode() {}

    AAINode *m_pNode;     // 0x8
    AStarNode *m_pParent; // 0xC
    TFLOAT m_fCost;       // 0x10: from the start
    TFLOAT m_fGuess;      // 0x14: the guess to the goal
    TFLOAT m_fTotal;      // 0x18
};

// Sorts the open list by the total cost (a new entry goes before the first
// one with a higher total).
struct AStarNodeSortResults {
    TINT operator()(const AStarNode &a_rcVal1, const AStarNode &a_rcVal2) const
    {
        if (a_rcVal1.m_fTotal < a_rcVal2.m_fTotal)
            return -1;
        TBOOL bGreater = a_rcVal1.m_fTotal > a_rcVal2.m_fTotal;
        return bGreater;
    }
};

typedef T2SortedList<AStarNode, T2DList<AStarNode>, AStarNodeSortResults> AStarSortedList;

// The level's AI network (OpenToshi's; Nicktoons Unite! has an older one):
// the nodes and links loaded from the level's data in steps, or built by the
// network editor (AAINetworkCreationState), a hash of the nodes, and the A*
// path search. Code in game/AAINetwork.cpp.
class AAINetwork : public TSingleton<AAINetwork> {
public:
    enum {
        MAX_NODES = 500,
        // The size of the loader's table from a node's id to the node.
        MAX_FILE_NODES = 32000
    };

    // m_iLoadState
    enum LOADSTATE {
        LOADSTATE_Alloc,
        LOADSTATE_Nodes,
        LOADSTATE_Links,
        LOADSTATE_CreateHash,
        LOADSTATE_HashNodes,
        LOADSTATE_Done
    };

    typedef AAINodeHash::NodeRef SortedNodeRef;

    // Sorts the closest nodes by distance, nearest first.
    struct SortNodeByDist {
        TINT operator()(const SortedNodeRef &a_rcVal1, const SortedNodeRef &a_rcVal2) const
        {
            TFLOAT fDiff = a_rcVal1.m_fDistSq - a_rcVal2.m_fDistSq;
            if (fDiff > 0.0f)
                return 1;
            if (fDiff < 0.0f)
                return -1;
            return 0;
        }
    };

    typedef T2SortedVector<SortedNodeRef, T2Vector<SortedNodeRef, MAX_NODES>, SortNodeByDist> ClosestNodes;

    // An entry of BuildSegments' two node lists. The empty destructor makes
    // the list's DeleteAll test each entry for TNULL before freeing it.
    struct SegmentEntry : public T2DList<SegmentEntry>::Node {
        ~SegmentEntry() {}
        AAINode *m_pNode; // 0x8
    };

    // The link builder's list of candidate nodes.
    struct NodeArray {
        AAINode **m_ppNodes; // 0x0
        TINT m_iNumNodes;    // 0x4
        TINT m_iMaxNodes;    // 0x8
    };

    // A node of a network file (0x1C bytes).
    struct NodeData {
        TUINT32 m_uiID;       // 0x00
        TUINT32 m_uiFlags;    // 0x04
        TFLOAT m_fX;          // 0x08: the position
        TFLOAT m_fY;          // 0x0C
        TFLOAT m_fZ;          // 0x10
        TFLOAT m_fW;          // 0x14
        TUINT8 m_uiSegmentID; // 0x18
        TUINT8 m_uiNumLinks;  // 0x19: in version 1 with a flag, and later
    };

    // A link of a network file (0x10 bytes).
    struct LinkData {
        TINT m_iNodeA;         // 0x00
        TINT m_iNodeB;         // 0x04
        TUINT32 m_uiFlags;     // 0x08
        TUINT32 m_uiMoveType;  // 0x0C
    };

    // The "Header" symbol of a network file.
    struct Header {
        TUINT32 m_uiVersion; // 0x00: low byte flags, high word version
        TINT m_iNumNodes;    // 0x04
        TINT m_iNumLinks;    // 0x08
        LinkData *m_pLinks;  // 0x0C
        NodeData *m_pNodes;  // 0x10
    };

    AAINetwork();
    ~AAINetwork();

    // Deletes every node and link.
    void Clear();

    AAINode *CreateNode();
    void DeleteNode(AAINode *a_pNode);

    // The closest node within a_fRange that isn't one of a_ppIgnore.
    AAINode *GetClosestNode(const TVector4 &a_rvPosition, TFLOAT a_fRange, AAINode **a_ppIgnore, TINT a_iNumIgnore);
    // GetClosestNodes into m_oClosestNodes (cleared first).
    ClosestNodes &GetClosestNodes2(const TVector4 &a_rvPosition, TINT a_iMaxNodes, TFLOAT a_fRange, TUINT8 a_uiNodeMaskFlags);
    // Adds the nodes within a_fRange to a_rNodes, sorted by distance (at
    // most a_iMaxNodes: then a nearer node replaces the farthest).
    void GetClosestNodes(const TVector4 &a_rvPosition, ClosestNodes &a_rNodes, TINT a_iMaxNodes, TFLOAT a_fRange,
                         TUINT8 a_uiNodeMaskFlags);

    AAILink *CreateLink(AAINode *a_pNodeA, AAINode *a_pNodeB);
    void DeleteLink(AAILink *a_pLink);
    AAILink *FindLink(AAINode *a_pNodeA, AAINode *a_pNodeB);
    AAILink *FindLink(AAINode *a_pNode);

    // a_pNode's entry in a_rList, or TNULL. Not used: the search marks the
    // nodes instead.
    static AStarNode *FindNodeInList(AAINode *a_pNode, T2DList<AStarNode> &a_rList) TSTRIPPED;

    // Searches from a_pStart for a_pGoal; TTRUE if it is found or a node of
    // segment a_iSegment is linked on the way.
    TBOOL IsNodeReachable(AAINode *a_pStart, AAINode *a_pGoal, TINT a_iSegment);
    // The A* path from a_pStart to a_pGoal: m_apPath (the goal first,
    // a_rPathLength nodes), or TNULL. a_iStaleFlags goes to MoveCost;
    // a_iUnk is unused.
    AAINode **FindPath(AAINode *a_pStart, AAINode *a_pGoal, ABaseEntity *a_pEntity, TINT &a_rPathLength,
                       TINT a_iStaleFlags, TINT a_iUnused, TFLOAT *a_pCost);

    TFLOAT AStarHeuristic(AAINode *a_pNode, AAINode *a_pGoal);
    TFLOAT MoveCost(AAINode *a_pFrom, AAINode *a_pTo, ABaseEntity *a_pEntity, TINT a_iStaleFlags);

    void InitLoad();
    // One step of the loading (at most about 15 ms); TTRUE once it's done.
    TBOOL Load(TTRB *a_pTRB);
    void LoadLinks(LinkData *a_pLinks, TINT a_iCount, AAINode **a_ppNodes, TINT a_iMaxNodes, TUINT32 a_uiVersion,
                   TINT a_iStart, TINT a_iEnd);
    void LoadNodes(NodeData *a_pNodes, TINT a_iCount, AAINode **a_ppNodes, TINT a_iMaxNodes, TUINT32 a_uiVersion,
                   TINT a_iStart, TINT a_iEnd);

    // Does nothing.
    void Unk7F150830(TFLOAT a_fDeltaTime);
    // Deletes the links flagged 1 of every node.
    void DeleteFlaggedLinks();
    // Deletes every link.
    void DeleteAllLinks();
    // The editor's Auto Build button: links every node to the nearby nodes
    // that a probe entity can move to, then divides the nodes into segments
    // and removes the links that aren't needed.
    void BuildLinks();
    // Removes a node's links whose ends have another path that isn't much
    // longer.
    void DeleteUnneededLinks(AAINode *a_pNode);
    // Gives every node a segment: nodes that can reach each other share one.
    void AssignSegments();
    // Deletes every link of a_pNode.
    void DeleteNodeLinks(AAINode *a_pNode);
    // Deletes the links flagged 1 of a_pNode.
    void DeleteFlaggedNodeLinks(AAINode *a_pNode);
    // Adds to a_pNearby the nodes within 10 units of a_pNode that aren't
    // linked to it (and aren't flagged 0x10).
    void GetNearbyNodes(AAINode *a_pNode, NodeArray *a_pNearby);
    // Deletes the nodes without links, and the nodes whose only link goes
    // to a node with only that link.
    void DeleteLooseNodes();
    // Links a_pNode to each node of a_pNearby that a_pProbeEntity's move
    // probe can walk to and back (within twice its height), or else jump.
    void LinkNearbyNodes(AAINode *a_pNode, NodeArray *a_pNearby, AInvisibleEntity *a_pProbeEntity);

    // Puts nodes on a floor triangle: one in its middle, or first splits it in
    // three when it is big. Not used.
    void PlaceNodes(TVector3 **a_ppVertices, const TMatrix44 &a_rcTransform, TBOOL a_bSplit) TSTRIPPED;

    // Delete a node or a link, unless it is in the loader's arrays (a node
    // there is only taken out of the hash).
    void FreeNode(AAINode *a_pNode);
    void FreeLink(AAILink *a_pLink);

    // Adds 256 entries to the A* pool.
    void FillAStarPool()
    {
        for (TINT i = 256; i != 0; i--)
            m_oAStarPool.PushBack(new AStarNode);
    }

    // 0x0 is TSingleton (an empty base takes a word here).
    T2SList<AAILink> *m_pLinks;          // 0x0004
    T2SList<AAINode> *m_pNodes;          // 0x0008
    TINT m_iKeepArrays;                       // 0x000C
    TUINT16 m_uiNextNodeID;              // 0x0010
    T2DList<AStarNode> m_oAStarPool;     // 0x0014
    AAINodeHash *m_pNodeHash;            // 0x001C
    ClosestNodes m_oClosestNodes;        // 0x0020
    TINT m_iLoadState;                   // 0x0FC4: LOADSTATE
    TINT m_iLoadNode;                    // 0x0FC8
    TINT m_iLoadLink;                    // 0x0FCC
    AAINode **m_ppLoadNodes;             // 0x0FD0: from a node's id to the node
    T2SList<AAINode>::Iterator m_itHash; // 0x0FD4: the next node to hash
    AAINode *m_pNodeBlock;               // 0x0FD8
    AAILink *m_pLinkBlock;               // 0x0FDC
    AAINode *m_apPath[128];              // 0x0FE0
};

#endif
