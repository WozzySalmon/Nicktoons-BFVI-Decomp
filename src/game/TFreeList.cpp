// Unit 0x7F168EA4-0x7F169098: TFreeList.
#include <new>
#include "toshi/TFreeList.h"
#include "toshi/TMemory.h"

TFreeList *TFreeList::ms_pLastList = TNULL;

void TFreeList::DeinitialiseAll()
{
    for (TFreeList *pList = ms_pLastList; pList; pList = pList->m_pPrevList)
        pList->FreeChunks();
}

TFreeList::TFreeList(TUINT a_uiItemSize, TINT a_iInitialSize, TINT a_iGrowSize, const TCHAR *a_szName)
{
    m_uiItemSize = a_uiItemSize;
    m_iCapacity = 0;
    m_pFreeHead = TNULL;
    m_pBlocks = TNULL;
    m_iUnused18 = 0;
    m_iGrowSize = a_iGrowSize;
    if (m_iGrowSize < 0)
        m_iGrowSize = 8;
    m_iCapacity = a_iInitialSize;
    m_pPrevList = ms_pLastList;
    ms_pLastList = this;
}

TFreeList::~TFreeList()
{
}

void TFreeList::FreeChunks()
{
    while (m_pBlocks) {
        Node *pBlock = m_pBlocks;
        m_pBlocks = pBlock->m_pNext;
        TFree(pBlock);
    }
}

void TFreeList::Delete(void *a_pData)
{
    Node *pNode = (Node *)a_pData;
    if (m_pFreeHead == TNULL) {
        m_pFreeHead = pNode;
        pNode->m_pNext = TNULL;
    } else {
        pNode->m_pNext = m_pFreeHead;
        m_pFreeHead = pNode;
    }
}
