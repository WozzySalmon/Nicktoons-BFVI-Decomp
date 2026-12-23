#ifndef GAME_TUNK80135530_H
#define GAME_TUNK80135530_H

#include "game/TUnkSingletonBase.h"

class ABaseEntity;
class TUnk7F082750;
class TUnk7F0C54F4;
class TVector4;

// An entity that a search found, and how far away it is.
struct TUnk7F0C4B38Result {
    ABaseEntity *m_pEntity;
    TFLOAT m_fDistance;
};

inline TUnk7F0C4B38Result &TUnk7F0C4B38ResultAt(TUnk7F0C4B38Result *a_pResults, TUINT32 a_uiIndex)
{
    return *(TUnk7F0C4B38Result *)(a_uiIndex * sizeof(TUnk7F0C4B38Result) + (TUINT)a_pResults);
}

// Which entities a search takes.
class TUnk7F0C6D70Filter {
public:
    virtual TBOOL Accept(ABaseEntity *a_pEntity) = 0;
};

// All but one.
class TUnk7F0C7298 : public TUnk7F0C6D70Filter {
public:
    TUnk7F0C7298(ABaseEntity *a_pIgnore) : m_pIgnore(a_pIgnore) {}
    virtual TBOOL Accept(ABaseEntity *a_pEntity) __asm__("fn_7F0C7298");

    ABaseEntity *m_pIgnore; // 0x4
};

// The ones with a model (flag 0x40000).
class TUnk7F0C726C : public TUnk7F0C6D70Filter {
public:
    TUnk7F0C726C() {}
    virtual TBOOL Accept(ABaseEntity *a_pEntity) __asm__("fn_7F0C726C");
};

struct TUnk7F0C6A88Cell;

// An entity in a cell's list (0x14 bytes).
struct TUnk7F0C6A88Item {
    TUnk7F0C6A88Item()
    {
        m_pEntity = TNULL;
        m_pNextOfEntity = TNULL;
        m_pNext = m_pPrev = this;
        m_pCell = TNULL;
    }

    TBOOL IsLinked() const { return m_pNext != this && m_pPrev != this; }

    void InsertAfter(TUnk7F0C6A88Item *a_pItem)
    {
        m_pPrev = a_pItem;
        m_pNext = a_pItem->m_pNext;
        m_pNext->m_pPrev = this;
        m_pPrev->m_pNext = this;
    }

    void Remove()
    {
        m_pNext->m_pPrev = m_pPrev;
        m_pPrev->m_pNext = m_pNext;
        m_pPrev = this;
        m_pNext = this;
    }

    ABaseEntity *m_pEntity;            // 0x0
    TUnk7F0C6A88Item *m_pNextOfEntity; // 0x4: the entity's place in another cell
    TUnk7F0C6A88Item *m_pNext;         // 0x8
    TUnk7F0C6A88Item *m_pPrev;         // 0xC
    TUnk7F0C6A88Cell *m_pCell;         // 0x10
};

// A cell of the grid (0x2C bytes). The items here are the ends of the lists.
struct TUnk7F0C6A88Cell {
    TUnk7F0C6A88Cell() : m_uiSearch(0) {}

    TUnk7F0C6A88Item m_oEntities; // 0x0
    TUnk7F0C6A88Item m_oOthers;   // 0x14: those with flag 0x20000
    TUINT m_uiSearch;             // 0x28: the last search that looked here
};

// The level's entities in a grid seen from above, to find those near a point
// (0x1F7E8 bytes). The cells are shared (a hash of x and z picks one). Code in
// game/Unk7F0C6820.cpp.
class TUnk80135530 : public TUnkSingletonBase<TUnk80135530> {
public:
    enum {
        NUM_CELLS = 0x200,
        MAX_RESULTS = 500,
        MAX_ITEMS = 0x1400
    };

    TUnk80135530() __asm__("fn_7F0C6820");
    virtual ~TUnk80135530();

    void Unk7F0C6964(ABaseEntity *a_pEntity) __asm__("fn_7F0C6964");
    void Unk7F0C69C8(TUnk7F0C54F4 *a_pSystem, TFLOAT a_fMinX, TFLOAT a_fMinZ, TFLOAT a_fMaxX, TFLOAT a_fMaxZ, TINT a_iCellsX,
                     TINT a_iCellsZ) __asm__("fn_7F0C69C8");
    void Unk7F0C6A88(ABaseEntity *a_pEntity, TINT a_iUnk) __asm__("fn_7F0C6A88");
    // The entities within a_fRadius of a_rcPosition. The height counts with
    // a_bHeight; without a_bSkipOthers it also looks at the ones with flag
    // 0x20000.
    TUnk7F0C4B38Result *Unk7F0C6D70(const TVector4 &a_rcPosition, TFLOAT a_fRadius, TUINT32 *a_puiCount, TUnk7F0C6D70Filter *a_pFilter,
                                    TBOOL a_bHeight, TUINT32 a_uiMax, TINT a_iUnk2, TBOOL a_bSkipOthers) __asm__("fn_7F0C6D70");
    // TFALSE when there are a_uiMax results.
    TBOOL Unk7F0C7064(TUnk7F0C6A88Item *a_pList, const TVector4 &a_rcPosition, TFLOAT a_fRadius, TUINT32 *a_puiCount,
                      TUINT32 a_uiMax, TBOOL a_bHeight, TUnk7F0C6D70Filter *a_pFilter) __asm__("fn_7F0C7064");
    // The number of a new search.
    TUINT Unk7F0C7210() __asm__("fn_7F0C7210");

    TUnk7F0C6A88Cell *GetCell(TINT a_iX, TINT a_iZ)
    {
        TINT iHash = a_iX * 0x8DA6B343 + a_iZ * 0xD8163841;
        iHash &= NUM_CELLS - 1;
        return &m_aCells[iHash];
    }

    static TUnk80135530 *ms_pSingleton __asm__("lbl_80135530");
    static TUINT sm_uiSearch __asm__("lbl_80135534");

    // 0x0 is the empty base.
    TUnk7F0C54F4 *m_pSystem; // 0x4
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
    TUnk7F0C6A88Cell m_aCells[NUM_CELLS];       // 0x30
    TUnk7F0C4B38Result m_aResults[MAX_RESULTS]; // 0x5830
    TUnk7F0C6A88Item m_oFree;                   // 0x67D0
    TUnk7F0C6A88Item m_aItems[MAX_ITEMS];       // 0x67E4
};

extern TUnk80135530 *lbl_80135530 __asm__("lbl_80135530");

#endif
