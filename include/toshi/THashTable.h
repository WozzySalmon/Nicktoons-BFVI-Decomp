#ifndef TOSHI_THASHTABLE_H
#define TOSHI_THASHTABLE_H

#include "toshi/Defines.h"

// Toshi's fixed-size hash table of fixed-size items (0x2C bytes), as in
// OpenToshi/OpenBarnyard: buckets map a hash to a chain of nodes, each node
// points at an item in the item array.
class THashTable {
public:
    struct HashNode {
        TINT iNext;      // 0x0
        TINT iItemIndex; // 0x4
    };

    enum { INVALID_BUCKET_ID = -1 };

    typedef TUINT32 (*t_ItemHashFunc)(void *a_pMem, TINT a_iSize, TINT a_iMaxValue);
    typedef TBOOL (*t_ItemCompareFunc)(void *a_pMem1, void *a_pMem2, TINT a_iSize);

    THashTable();
    ~THashTable();

    TBOOL Create(TINT a_iItemCountTotal, TINT a_iItemSize, TINT a_iBucketSize, TINT a_iHashNodeCount);
    void Destroy();

    t_ItemHashFunc SetItemHashFunction(t_ItemHashFunc a_fnHash);
    t_ItemCompareFunc SetItemCompareFunction(t_ItemCompareFunc a_fnCompare);

    HashNode *Find(void *a_pData);
    HashNode *Append(void *a_pData);
    HashNode *Insert(void *a_pData);

    void *GetItemArray();
    TINT GetItemSize();
    TINT GetItemCount();
    TINT GetItemCountTotal();
    TINT *GetBuckets();

    static TUINT32 DefaultItemHashFunc(void *a_pMem, TINT a_iSize, TINT a_iMaxValue) __asm__("fn_7F168FC4");
    static TBOOL DefaultItemCompareFunc(void *a_pMem1, void *a_pMem2, TINT a_iSize) __asm__("fn_7F169010");

private:
    TINT m_iBucketSize;         // 0x00
    TINT m_iItemSize;           // 0x04
    TINT m_iItemCount;          // 0x08
    TINT m_iItemCountTotal;     // 0x0C
    TINT m_iHashNodeCountTotal; // 0x10
    TINT m_iHashNodeCount;      // 0x14
    TINT *m_pBuckets;           // 0x18
    HashNode *m_pHashNodes;     // 0x1C
    TUINT8 *m_pItems;           // 0x20
    t_ItemHashFunc m_ItemHashFunc;       // 0x24
    t_ItemCompareFunc m_ItemCompareFunc; // 0x28
};

#endif
