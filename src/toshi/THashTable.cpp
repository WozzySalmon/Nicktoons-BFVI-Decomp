// Unit 0x7F168FC4-0x7F169434: THashTable, as in OpenBarnyard.
#include <new>
#include "toshi/THashTable.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"

TUINT32 THashTable::DefaultItemHashFunc(void *a_pMem, TINT a_iSize, TINT a_iMaxValue)
{
    TUINT8 *pBuffer = (TUINT8 *)a_pMem;
    TUINT32 uiHash = 0;
    for (TINT i = 0; i < a_iSize; i++) {
        uiHash = (uiHash << 4) + pBuffer[i];
        TUINT32 uiHigh = uiHash & 0xF0000000;
        if (uiHigh != 0) {
            uiHash ^= uiHigh >> 24;
            uiHash ^= uiHigh;
        }
    }
    return uiHash % a_iMaxValue;
}

TBOOL THashTable::DefaultItemCompareFunc(void *a_pMem1, void *a_pMem2, TINT a_iSize)
{
    return TUtil::MemCompare(a_pMem1, a_pMem2, a_iSize) == 0;
}

THashTable::THashTable()
{
    m_iBucketSize = 0;
    m_iItemSize = 0;
    m_iItemCount = 0;
    m_iItemCountTotal = 0;
    m_iHashNodeCountTotal = 0;
    m_iHashNodeCount = 0;
    m_pBuckets = TNULL;
    m_pHashNodes = TNULL;
    m_pItems = TNULL;
    m_ItemHashFunc = TNULL;
    m_ItemCompareFunc = TNULL;
}

THashTable::~THashTable()
{
}

TBOOL THashTable::Create(TINT a_iItemCountTotal, TINT a_iItemSize, TINT a_iBucketSize, TINT a_iHashNodeCount)
{
    if (m_pBuckets != TNULL)
        return TFALSE;

    if (a_iItemCountTotal > a_iHashNodeCount)
        a_iHashNodeCount = a_iItemCountTotal;

    m_iItemSize = a_iItemSize;
    m_iBucketSize = a_iBucketSize;
    m_iHashNodeCountTotal = a_iHashNodeCount;
    m_iItemCount = 0;
    m_iItemCountTotal = a_iItemCountTotal;

    m_pBuckets = new TINT[m_iBucketSize];
    m_pHashNodes = new HashNode[m_iHashNodeCountTotal];
    m_pItems = new TUINT8[m_iItemSize * m_iItemCountTotal];

    SetItemHashFunction(DefaultItemHashFunc);
    SetItemCompareFunction(DefaultItemCompareFunc);

    for (TINT i = 0; i < m_iBucketSize; i++)
        m_pBuckets[i] = INVALID_BUCKET_ID;

    return TTRUE;
}

void THashTable::Destroy()
{
    delete[] m_pBuckets;
    m_pBuckets = TNULL;
    delete[] m_pHashNodes;
    m_pHashNodes = TNULL;
    delete[] m_pItems;
}

THashTable::t_ItemHashFunc THashTable::SetItemHashFunction(t_ItemHashFunc a_fnHash)
{
    t_ItemHashFunc fnOld = m_ItemHashFunc;
    m_ItemHashFunc = a_fnHash;
    return fnOld;
}

THashTable::t_ItemCompareFunc THashTable::SetItemCompareFunction(t_ItemCompareFunc a_fnCompare)
{
    t_ItemCompareFunc fnOld = m_ItemCompareFunc;
    m_ItemCompareFunc = a_fnCompare;
    return fnOld;
}

THashTable::HashNode *THashTable::Find(void *a_pData)
{
    if (GetBuckets() == TNULL)
        return TNULL;

    TUINT32 uiHash = m_ItemHashFunc(a_pData, m_iItemSize, m_iBucketSize);
    TINT iNode = m_pBuckets[uiHash];
    while (iNode != INVALID_BUCKET_ID) {
        HashNode *pNodes = m_pHashNodes;
        HashNode *pNode = &pNodes[iNode];
        if (m_ItemCompareFunc(a_pData, m_pItems + m_iItemSize * pNode->iItemIndex, m_iItemSize) == TTRUE)
            return pNode;
        iNode = pNodes[iNode].iNext;
    }
    return TNULL;
}

THashTable::HashNode *THashTable::Append(void *a_pData)
{
    if (GetBuckets() == TNULL)
        return TNULL;

    if (m_iHashNodeCount == m_iHashNodeCountTotal || m_iItemCount == m_iItemCountTotal)
        return TNULL;

    TUINT32 uiHash = m_ItemHashFunc(a_pData, m_iItemSize, m_iBucketSize);
    HashNode *pNode = &m_pHashNodes[m_iHashNodeCount];
    pNode->iNext = m_pBuckets[uiHash];
    pNode->iItemIndex = m_iItemCount;

    TUtil::MemCopy(m_pItems + m_iItemCount * m_iItemSize, a_pData, m_iItemSize);

    m_pBuckets[uiHash] = m_iHashNodeCount;
    m_iHashNodeCount++;
    m_iItemCount++;

    return pNode;
}

THashTable::HashNode *THashTable::Insert(void *a_pData)
{
    if (GetBuckets() == TNULL)
        return TNULL;

    HashNode *pNode = Find(a_pData);
    if (pNode == TNULL)
        pNode = Append(a_pData);
    return pNode;
}

TINT *THashTable::GetBuckets()
{
    return m_pBuckets;
}
