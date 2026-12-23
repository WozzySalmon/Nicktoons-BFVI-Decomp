#ifndef GAME_AAINODE_H
#define GAME_AAINODE_H

#include "toshi/T2DynamicVector.h"
#include "toshi/T2SList.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

class AAINode;
struct AStarNode;

// A link between two AI nodes (OpenToshi's), 0x14 bytes. Code in
// game/Unk7F151F70.cpp.
class AAILink : public T2SList<AAILink>::Node {
public:
    // m_uiFlags
    enum {
        FLAG_Stale = 0x20,
        FLAG_InBlock = 0x40 // in the array of AAINetwork's loader
    };

    enum MOVETYPE {
        MOVETYPE_Walk,
        MOVETYPE_Jump
    };

    AAILink() : m_pNodeA(TNULL), m_pNodeB(TNULL), m_uiFlags(0), m_uiMoveType(MOVETYPE_Walk) {}
    AAILink(AAINode *a_pNodeA, AAINode *a_pNodeB, TUINT8 a_uiMoveType = MOVETYPE_Walk)
        : m_pNodeA(a_pNodeA), m_pNodeB(a_pNodeB), m_uiFlags(0), m_uiMoveType(a_uiMoveType)
    {
    }

    ~AAILink() {}

    TBOOL IsFlagged(TUINT8 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }
    TUINT8 GetFlags() const { return m_uiFlags; }
    void SetFlag(TUINT8 a_uiFlag) { m_uiFlags |= a_uiFlag; }
    void ClearFlag(TUINT8 a_uiFlag) { m_uiFlags &= ~a_uiFlag; }
    void SetMoveType(TUINT32 a_uiMoveType) { m_uiMoveType = a_uiMoveType; }

    // Sets up a link of the loader's array.
    void Create(AAINode *a_pNodeA, AAINode *a_pNodeB, TUINT32 a_uiMoveType)
    {
        m_pNodeA = a_pNodeA;
        m_pNodeB = a_pNodeB;
        m_uiFlags = FLAG_InBlock;
        m_uiMoveType = a_uiMoveType;
        m_pNext = this;
    }

    // Stale for a_fTime seconds (the path finder avoids it meanwhile); 0 for
    // no longer.
    void SetStale(TFLOAT a_fTime);
    TBOOL IsStaleImp();
    TBOOL IsStale()
    {
        if (m_uiFlags & FLAG_Stale)
            return IsStaleImp();
        return TFALSE;
    }
    // The node at the link's other end from a_pNode.
    AAINode *GetOtherNode(AAINode *a_pNode) const { return a_pNode == m_pNodeA ? m_pNodeB : m_pNodeA; }

    TFLOAT m_fStaleTime; // 0x4: the scheduler's time when it stops being stale
    AAINode *m_pNodeA;   // 0x8
    AAINode *m_pNodeB;   // 0xC
    TUINT8 m_uiFlags;    // 0x10
    TUINT8 m_uiMoveType; // 0x11
};

// A node of the AI network (OpenToshi's), 0x40 bytes. Code in
// game/Unk7F151F70.cpp.
class AAINode : public T2SList<AAINode>::Node {
public:
    // m_uiFlags (the path searches' list marks)
    enum {
        FLAG_InClosedList = 0x20,
        FLAG_InOpenList = 0x40,
        FLAG_InBlock = 0x200 // in the array of AAINetwork's loader
    };

    AAINode(TUINT16 a_uiID, TINT a_iNumLinks);
    AAINode();
    ~AAINode();

    // Sets a node up again, with room for a_iNumLinks links.
    void Create(TUINT16 a_uiID, TINT a_iNumLinks);
    void AddLink(AAILink *a_pLink);
    void RemoveLink(AAILink *a_pLink);
    // The link to a_pNode (TNULL if they aren't linked).
    AAILink *GetLinkTo(AAINode *a_pNode);

    TBOOL IsFlagged(TUINT16 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }
    void SetFlag(TUINT16 a_uiFlag) { m_uiFlags |= a_uiFlag; }
    void ClearFlag(TUINT16 a_uiFlag) { m_uiFlags &= ~a_uiFlag; }
    void SetSegmentID(TUINT8 a_uiSegmentID) { m_uiSegmentID = a_uiSegmentID; }

    T2DynamicVector<AAILink *> m_oLinks; // 0x4
    AStarNode *m_pAStarNode;             // 0x1C: its entry in the path search's lists
    TVector4 m_vPosition __attribute__((aligned(16))); // 0x20: the node takes 0x40 bytes
    TUINT16 m_uiID;                      // 0x30
    TUINT16 m_uiFlags;                   // 0x32
    TUINT8 m_uiSegmentID;                // 0x34: nodes of different segments aren't connected
};

class AAINodeHash;

template <> class TSingleton<AAINodeHash> {
public:
    TSingleton();
    ~TSingleton();

    static AAINodeHash *GetSingleton() { return ms_pSingleton; }

    static AAINodeHash *ms_pSingleton __asm__("lbl_8013561C");
};

// The 2D (x and z) hash of the network's nodes (OpenToshi's), 0x4FC0 bytes:
// 64x64 buckets of node references (the grid of m_uiDivX by m_uiDivY cells
// wraps onto them) and the results of the vicinity searches. Code in
// game/Unk7F152690.cpp.
class AAINodeHash : public TSingleton<AAINodeHash> {
public:
    enum {
        BUCKETS_DIV = 64,
        MAX_RESULTS = 500,
        REFS_PER_ADD = 1024
    };

    // A reference to a node in a bucket or in the free list.
    struct HashRef : public T2SList<HashRef>::Node {
        AAINode *m_pNode; // 0x4
    };

    typedef T2SList<HashRef> HashBucket;

    // A node found by VicinityHashCompare and its squared distance.
    struct NodeRef {
        AAINode *m_pNode; // 0x0
        TFLOAT m_fDistSq; // 0x4
    };

    AAINodeHash(TFLOAT a_fMinX, TFLOAT a_fMinY, TFLOAT a_fMaxX, TFLOAT a_fMaxY, TUINT a_uiDivX, TUINT a_uiDivY);
    ~AAINodeHash();

    void Hash(AAINode *a_pNode);
    void Release(AAINode *a_pNode);
    HashBucket *GetBucket(TFLOAT a_fX, TFLOAT a_fY);
    // The nodes within a_fRange that have a flag of a_uiNodeMaskFlags.
    NodeRef *VicinityHashCompare(const TVector4 &a_rcPosition, TFLOAT a_fRange, TUINT &a_ruiNumNodes, TUINT a_uiMaxNodes, TUINT8 a_uiNodeMaskFlags);
    // The linker left it out (it converted an int to a float).
    static TFLOAT UnkStripped(TINT a_iValue) TSTRIPPED;

private:
    // Adds REFS_PER_ADD references to the free list.
    void AddFreeRefs()
    {
        for (TINT i = 0; i < REFS_PER_ADD; i++) {
            HashRef *pRef = new HashRef;
            pRef->m_pNode = TNULL;
            m_oFreeRefs.PushBack(pRef);
        }
    }

    TINT GetX(TFLOAT a_fX) const
    {
        TFLOAT fX = a_fX * m_fInvCellSizeX;
        if (!(fX >= 0.0f))
            return TINT(fX - 1.0f);
        return TINT(fX);
    }

    TINT GetY(TFLOAT a_fY) const
    {
        TFLOAT fY = a_fY * m_fInvCellSizeY;
        if (!(fY >= 0.0f))
            return TINT(fY - 1.0f);
        return TINT(fY);
    }

    HashBucket &GetBucket(TINT a_iX, TINT a_iY) { return m_aBuckets[a_iX & (BUCKETS_DIV - 1)][a_iY & (BUCKETS_DIV - 1)]; }

    // 0x0 is TSingleton (an empty base takes a word here).
    HashBucket m_oFreeRefs;                          // 0x4
    HashBucket m_aBuckets[BUCKETS_DIV][BUCKETS_DIV]; // 0x8
    TFLOAT m_fOffsetX;                               // 0x4008
    TFLOAT m_fOffsetY;                               // 0x400C
    TUINT m_uiDivX;                                  // 0x4010
    TUINT m_uiDivY;                                  // 0x4014
    TFLOAT m_fInvCellSizeX;                          // 0x4018
    TFLOAT m_fInvCellSizeY;                          // 0x401C
    NodeRef m_aResults[MAX_RESULTS];                 // 0x4020
};

#endif
