#ifndef TOSHI_TUNK7F173460_H
#define TOSHI_TUNK7F173460_H

#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"

// The addresses of a stack's blocks.
class TUnkPointerVector : public T2GenericDynamicVector {
public:
    TUnkPointerVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2GenericDynamicVector(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(void *))
    {
    }
    ~TUnkPointerVector()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(void *));
        else
            m_poElements = TNULL;
    }

    // In game/Unk7F004000.cpp's original.
    void Clear() __asm__("fn_7F004FBC");
    void PushBack(void *const &a_rValue);
    void *&Back();
    void PopBack();
};

// A stack of fixed-size items that takes its memory in blocks (0x24 bytes;
// TUnk7F299EC0 in Nicktoons Unite!). Code in game/Unk7F173460.cpp.
class TUnk7F173460 {
public:
    TUnk7F173460(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize);
    void Push();
    void Pop();
    void Init(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize);

    void **GetBlocks() const { return (void **)m_vBlocks.m_poElements; }

    T2Allocator *m_pAllocator;   // 0x0
    TINT m_iItemSize;            // 0x4
    TINT m_iBlockItems;          // 0x8
    TINT m_iCount;               // 0xC
    TUnkPointerVector m_vBlocks; // 0x10
};

// The same for items of type T.
template <class T>
class TUnk7F173460Stack : public TUnk7F173460 {
public:
    TUnk7F173460Stack(T2Allocator *a_pAllocator, TINT a_iBlockItems)
        : TUnk7F173460(a_pAllocator, a_iBlockItems, sizeof(T))
    {
    }
    ~TUnk7F173460Stack() { Clear(); }

    T &Back();
    void PushBack(const T &a_rcItem);
    TINT Size() const;
    T &At(TINT a_iIndex);
    void PopBack();
    void Clear();
};

template <class T>
void TUnk7F173460Stack<T>::PopBack()
{
    Back().~T();
    Pop();
}

template <class T>
void TUnk7F173460Stack<T>::Clear()
{
    while (m_iCount != 0)
        PopBack();
}

template <class T>
T &TUnk7F173460Stack<T>::Back()
{
    TINT iIndex = m_iCount - 1;
    return *(T *)((TUINT8 *)GetBlocks()[iIndex / m_iBlockItems] + (iIndex % m_iBlockItems) * m_iItemSize);
}

template <class T>
void TUnk7F173460Stack<T>::PushBack(const T &a_rcItem)
{
    Push();
    new (&Back()) T(a_rcItem);
}

template <class T>
TINT TUnk7F173460Stack<T>::Size() const
{
    return m_iCount;
}

template <class T>
T &TUnk7F173460Stack<T>::At(TINT a_iIndex)
{
    return *(T *)((TUINT8 *)GetBlocks()[a_iIndex / m_iBlockItems] + (a_iIndex % m_iBlockItems) * m_iItemSize);
}

#endif
