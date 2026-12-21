// Seeded unit game/Unk7F0D4380.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

class TUnk7F0D4380 {
public:
    void Unk7F0D743C(TUINT32 a_uiVal) __asm__("fn_7F0D743C");
    TUINT32 m_uiUnk00;
};

void TUnk7F0D4380::Unk7F0D743C(TUINT32 a_uiVal) { m_uiUnk00 = a_uiVal; }

class TUnk7F0D4380ListNode0 : public T2DList<TUnk7F0D4380ListNode0>::Node {
public:
    virtual ~TUnk7F0D4380ListNode0();

    TINT m_iUnk08;       // 0x8
    TFLOAT m_fUnk0C;     // 0xC
    TVector4 m_vUnk10;   // 0x10
    TVector4 m_vUnk20;   // 0x20
};

class TUnk7F0D4380ListNode1 : public T2DList<TUnk7F0D4380ListNode1>::Node {
public:
    virtual ~TUnk7F0D4380ListNode1();

    TINT m_iUnk08;   // 0x8
    TFLOAT m_fUnk0C; // 0xC
};

class TUnk7F0D4380ListNode2 : public T2DList<TUnk7F0D4380ListNode2>::Node {
public:
    virtual ~TUnk7F0D4380ListNode2();

    TINT m_iUnk08; // 0x8
};

class TUnk7F0D4380Entry {
public:
    virtual ~TUnk7F0D4380Entry();

    TINT m_iUnk00;                               // 0x0
    TINT m_iUnk04;                               // 0x4
    T2DList<TUnk7F0D4380ListNode0> m_oList08;    // 0x8
};

template <>
TUnk7F0D4380ListNode0 *T2DList<TUnk7F0D4380ListNode0>::PopFront()
{
    TUnk7F0D4380ListNode0 *pItem = static_cast<TUnk7F0D4380ListNode0 *>(m_oRoot.m_pNext);
    pItem->Remove();
    return pItem;
}

template <>
TUnk7F0D4380ListNode1 *T2DList<TUnk7F0D4380ListNode1>::PopFront()
{
    TUnk7F0D4380ListNode1 *pItem = static_cast<TUnk7F0D4380ListNode1 *>(m_oRoot.m_pNext);
    pItem->Remove();
    return pItem;
}

template <>
TUnk7F0D4380ListNode2 *T2DList<TUnk7F0D4380ListNode2>::PopFront()
{
    TUnk7F0D4380ListNode2 *pItem = static_cast<TUnk7F0D4380ListNode2 *>(m_oRoot.m_pNext);
    pItem->Remove();
    return pItem;
}

template <>
TUnk7F0D4380ListNode2 *T2DList<TUnk7F0D4380ListNode2>::PopBack()
{
    TUnk7F0D4380ListNode2 *pItem = static_cast<TUnk7F0D4380ListNode2 *>(m_oRoot.m_pPrev);
    pItem->Remove();
    return pItem;
}

template <>
TUnk7F0D4380ListNode1 *T2DList<TUnk7F0D4380ListNode1>::PopBack()
{
    TUnk7F0D4380ListNode1 *pItem = static_cast<TUnk7F0D4380ListNode1 *>(m_oRoot.m_pPrev);
    pItem->Remove();
    return pItem;
}

template <>
TUnk7F0D4380ListNode0 *T2DList<TUnk7F0D4380ListNode0>::PopBack()
{
    TUnk7F0D4380ListNode0 *pItem = static_cast<TUnk7F0D4380ListNode0 *>(m_oRoot.m_pPrev);
    pItem->Remove();
    return pItem;
}

TUnk7F0D4380ListNode0::~TUnk7F0D4380ListNode0() {}
TUnk7F0D4380ListNode1::~TUnk7F0D4380ListNode1() {}
TUnk7F0D4380ListNode2::~TUnk7F0D4380ListNode2() {}
TUnk7F0D4380Entry::~TUnk7F0D4380Entry() {}
