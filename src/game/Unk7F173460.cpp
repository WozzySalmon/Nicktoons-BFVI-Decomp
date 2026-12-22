// Unit 0x7F173460-0x7F17367C: a stack of fixed-size items that takes its memory in blocks, as in Nicktoons Unite!.

#include <new>
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"

class TUnkPointerVector : public T2GenericDynamicVector {
public:
    TUnkPointerVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2GenericDynamicVector(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(void *))
    {
    }

    void PushBack(void *const &a_rValue);
    void *&Back();
    void PopBack();
};

class TUnk7F173460 {
public:
    TUnk7F173460(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize);
    void Push();
    void Pop();
    void Init(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize);

    T2Allocator *m_pAllocator; // 0x0
    TINT m_iItemSize;          // 0x4
    TINT m_iBlockItems;        // 0x8
    TINT m_iCount;             // 0xC
    TUnkPointerVector m_vBlocks; // 0x10
};

extern T2GlobalAllocator lbl_80136388;

TUnk7F173460::TUnk7F173460(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize)
    : m_pAllocator(a_pAllocator), m_iItemSize(0), m_iBlockItems(0), m_iCount(0),
      m_vBlocks(&lbl_80136388, 0x40, 0x40)
{
    Init(a_pAllocator, a_iBlockItems, a_iItemSize);
}

void TUnk7F173460::Push()
{
    if (m_iCount == (m_iCount / m_iBlockItems) * m_iBlockItems) {
        void *pBlock = m_pAllocator->Malloc(m_iBlockItems * m_iItemSize);
        m_vBlocks.PushBack(pBlock);
    }
    m_iCount++;
}

void TUnk7F173460::Pop()
{
    m_iCount--;
    if (m_iCount == (m_iCount / m_iBlockItems) * m_iBlockItems) {
        void *pBlock = m_vBlocks.Back();
        m_vBlocks.PopBack();
        m_pAllocator->Free(pBlock);
    }
}

void TUnk7F173460::Init(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize)
{
    m_pAllocator = a_pAllocator;
    m_iItemSize = a_iItemSize;
    m_iBlockItems = a_iBlockItems;
    m_iCount = 0;
}

void TUnkPointerVector::PushBack(void *const &a_rValue)
{
    Grow(1, sizeof(void *));
    new (&((void **)m_poElements)[m_iNumElements]) (void *)(a_rValue);
    m_iNumElements++;
}

void *&TUnkPointerVector::Back()
{
    return ((void **)m_poElements)[m_iNumElements - 1];
}

void TUnkPointerVector::PopBack()
{
    m_iNumElements--;
}
