#ifndef GAME_AENTITYHASH_H
#define GAME_AENTITYHASH_H

#pragma interface

#include "game/TUnkSingletonBase.h"

class ABaseEntity;
class ACollisionObject;
class AEntityFactory;
class TVector4;

// An entity that a search found, and how far away it is.
struct AEntityHashResult {
    ABaseEntity *m_pEntity;
    TFLOAT m_fDistance;
};

inline AEntityHashResult &TUnk7F0C4B38ResultAt(AEntityHashResult *a_pResults, TUINT32 a_uiIndex) TSTRIPPED;
inline AEntityHashResult &TUnk7F0C4B38ResultAt(AEntityHashResult *a_pResults, TUINT32 a_uiIndex)
{
    return *(AEntityHashResult *)(a_uiIndex * sizeof(AEntityHashResult) + (TUINT)a_pResults);
}

// Which entities a search takes.
class AEntityHashFilter {
public:
    virtual TBOOL Accept(ABaseEntity *a_pEntity) = 0;
};

// All but one.
class AAllButOneFilter : public AEntityHashFilter {
public:
    AAllButOneFilter(ABaseEntity *a_pIgnore) TSTRIPPED;
    virtual TBOOL Accept(ABaseEntity *a_pEntity);

    ABaseEntity *m_pIgnore; // 0x4
};

inline AAllButOneFilter::AAllButOneFilter(ABaseEntity *a_pIgnore) : m_pIgnore(a_pIgnore) {}

// The ones with a model (flag 0x40000).
class AHasModelFilter : public AEntityHashFilter {
public:
    AHasModelFilter() TSTRIPPED;
    virtual TBOOL Accept(ABaseEntity *a_pEntity);
};

inline AHasModelFilter::AHasModelFilter() {}

struct AEntityHashBucket;

// An entity in a cell's list (0x14 bytes).
struct AEntityHashRef {
    AEntityHashRef() TSTRIPPED;

    TBOOL IsLinked() const TSTRIPPED;
    void InsertAfter(AEntityHashRef *a_pItem) TSTRIPPED;
    void Remove() TSTRIPPED;

    ABaseEntity *m_pEntity;            // 0x0
    AEntityHashRef *m_pNextOfEntity; // 0x4: the entity's place in another cell
    AEntityHashRef *m_pNext;         // 0x8
    AEntityHashRef *m_pPrev;         // 0xC
    AEntityHashBucket *m_pCell;         // 0x10
};

inline AEntityHashRef::AEntityHashRef()
{
    m_pEntity = TNULL;
    m_pNextOfEntity = TNULL;
    m_pNext = m_pPrev = this;
    m_pCell = TNULL;
}

inline TBOOL AEntityHashRef::IsLinked() const { return m_pNext != this && m_pPrev != this; }

inline void AEntityHashRef::InsertAfter(AEntityHashRef *a_pItem)
{
    m_pPrev = a_pItem;
    m_pNext = a_pItem->m_pNext;
    m_pNext->m_pPrev = this;
    m_pPrev->m_pNext = this;
}

inline void AEntityHashRef::Remove()
{
    m_pNext->m_pPrev = m_pPrev;
    m_pPrev->m_pNext = m_pNext;
    m_pPrev = this;
    m_pNext = this;
}

// A cell of the grid (0x2C bytes). The items here are the ends of the lists.
struct AEntityHashBucket {
    AEntityHashBucket() TSTRIPPED;

    AEntityHashRef m_oEntities; // 0x0
    AEntityHashRef m_oOthers;   // 0x14: those with flag 0x20000
    TUINT m_uiSearch;             // 0x28: the last search that looked here
};

inline AEntityHashBucket::AEntityHashBucket() : m_uiSearch(0) {}

// The level's entities in a grid seen from above, to find those near a point
// (0x1F7E8 bytes). The cells are shared (a hash of x and z picks one). Code in
// game/Unk7F0C6820.cpp.
class AEntityHash : public TUnkSingletonBase<AEntityHash> {
public:
    enum {
        NUM_CELLS = 0x200,
        MAX_RESULTS = 500,
        MAX_ITEMS = 0x1400
    };

    AEntityHash();
    virtual ~AEntityHash();

    void Remove(ABaseEntity *a_pEntity);
    void Init(AEntityFactory *a_pSystem, TFLOAT a_fMinX, TFLOAT a_fMinZ, TFLOAT a_fMaxX, TFLOAT a_fMaxZ, TINT a_iCellsX,
                     TINT a_iCellsZ);
    AEntityHashRef *Add(ABaseEntity *a_pEntity, TINT a_iUnk);
    // The entities within a_fRadius of a_rcPosition. The height counts with
    // a_bHeight; without a_bSkipOthers it also looks at the ones with flag
    // 0x20000.
    AEntityHashResult *Query(const TVector4 &a_rcPosition, TFLOAT a_fRadius, TUINT32 *a_puiCount, AEntityHashFilter *a_pFilter,
                                    TBOOL a_bHeight, TUINT32 a_uiMax, TINT a_iUnk2, TBOOL a_bSkipOthers);
    // TFALSE when there are a_uiMax results.
    TBOOL QueryList(AEntityHashRef *a_pList, const TVector4 &a_rcPosition, TFLOAT a_fRadius, TUINT32 *a_puiCount,
                      TUINT32 a_uiMax, TBOOL a_bHeight, AEntityHashFilter *a_pFilter);
    // The number of a new search.
    TUINT NextTimeStamp();

    // Writes how many entities each cell has to a file, and draws it. Nothing
    // calls them, so the linker left them out: written after OpenToshi's.
    void DumpBucketCounts(const TCHAR *a_szFileName) TSTRIPPED;
    void DebugRenderBucketCounts() TSTRIPPED;

    AEntityHashBucket *GetCell(TINT a_iX, TINT a_iZ) TSTRIPPED;

    static AEntityHash *ms_pSingleton __asm__("lbl_80135530");
    static TUINT sm_uiSearch __asm__("lbl_80135534");

    // 0x0 is the empty base.
    AEntityFactory *m_pSystem; // 0x4
    TFLOAT m_fMaxX;          // 0x8
    TFLOAT m_fMaxZ;          // 0xC
    TINT m_iCellsX;          // 0x10
    TINT m_iCellsZ;          // 0x14
    TFLOAT m_fOffsetX;       // 0x18
    TFLOAT m_fOffsetZ;       // 0x1C
    TFLOAT m_fCellX;         // 0x20: a cell's size
    TFLOAT m_fCellZ;         // 0x24
    TFLOAT m_fInvCellX;      // 0x28
    TFLOAT m_fInvCellZ;      // 0x2C
    AEntityHashBucket m_aCells[NUM_CELLS];       // 0x30
    AEntityHashResult m_aResults[MAX_RESULTS]; // 0x5830
    AEntityHashRef m_oFree;                   // 0x67D0
    AEntityHashRef m_aItems[MAX_ITEMS];       // 0x67E4
};

inline AEntityHashBucket *AEntityHash::GetCell(TINT a_iX, TINT a_iZ)
{
    // Christer Ericson's hash (Real-Time Collision Detection, 7.1.3), with
    // his two constants and his last step. The & already makes it positive.
    TINT iHash = a_iX * 0x8DA6B343 + a_iZ * 0xD8163841;
    iHash &= NUM_CELLS - 1;
    if (iHash < 0)
        iHash += NUM_CELLS;
    return &m_aCells[iHash];
}

extern AEntityHash *lbl_80135530 __asm__("lbl_80135530");

#endif
