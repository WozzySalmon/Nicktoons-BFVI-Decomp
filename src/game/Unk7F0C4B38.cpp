// Seeded unit game/Unk7F0C4B38.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/T2DList.h"
#include "toshi/T2Map.h"
#include "toshi/TStack.h"
#include "toshi/TTRB.h"

class TUnk7F0C4B38 {
public:
    TUINT32 Unk7F0C4B94() const __asm__("fn_7F0C4B94");
    void Unk7F0C4B8C();
    void Unk7F0C4B90();
    void Unk7F0C4B9C();
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
};

void TUnk7F0C4B38::Unk7F0C4B8C() {}
void TUnk7F0C4B38::Unk7F0C4B90() {}
TUINT32 TUnk7F0C4B38::Unk7F0C4B94() const { return m_uiUnk04; }
void TUnk7F0C4B38::Unk7F0C4B9C() {}

class TTRB;

struct TUnk7F0C4BA0Entry {
    const TCHAR *m_szUnk00;
    const TCHAR *m_szUnk04;
    const TCHAR *m_szUnk08;
    const TCHAR *m_szUnk0C;
    const TCHAR *m_szUnk10;
    const TCHAR *m_szUnk14;
    TTRB *m_pUnk18;
    TTRB *m_pUnk1C;
    TTRB *m_pUnk20;
    TTRB *m_pUnk24;
    TTRB *m_pUnk28;
};

struct TUnk7F0C4BA0Table {
    TINT m_iCount;
    TUnk7F0C4BA0Entry *m_pEntries;
};

class TUnk7F0C4BA0 {
public:
    TUnk7F0C4BA0Entry *Find(const TCHAR *a_szName) __asm__("fn_7F0C4F40");
    TTRB *Unk7F0C4FF8(const TCHAR *a_szName);
    TTRB *Unk7F0C501C(const TCHAR *a_szName);
    TTRB *Unk7F0C5040(const TCHAR *a_szName);
    TTRB *Unk7F0C5064(const TCHAR *a_szName);
    TTRB *Unk7F0C5088(const TCHAR *a_szName);
    void Unk7F0C4E5C() __asm__("fn_7F0C4E5C");

    TUnk7F0C4BA0Table *m_pUnk00;
    TTRB *m_pUnk04;
};

void TUnk7F0C4BA0::Unk7F0C4E5C()
{
    for (TINT i = 0; i < m_pUnk00->m_iCount; i++) {
        TUnk7F0C4BA0Entry *pEntry = &m_pUnk00->m_pEntries[i];
        if (pEntry->m_pUnk18)
            delete pEntry->m_pUnk18;
        if (pEntry->m_pUnk1C)
            delete pEntry->m_pUnk1C;
        if (pEntry->m_pUnk20)
            delete pEntry->m_pUnk20;
        if (pEntry->m_pUnk24)
            delete pEntry->m_pUnk24;
        if (pEntry->m_pUnk28)
            delete pEntry->m_pUnk28;
    }
    m_pUnk00 = TNULL;
    if (m_pUnk04)
        delete m_pUnk04;
    m_pUnk04 = TNULL;
}


TTRB *TUnk7F0C4BA0::Unk7F0C4FF8(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pUnk18;
}

TTRB *TUnk7F0C4BA0::Unk7F0C501C(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pUnk28;
}

TTRB *TUnk7F0C4BA0::Unk7F0C5040(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pUnk1C;
}

TTRB *TUnk7F0C4BA0::Unk7F0C5064(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pUnk20;
}

TTRB *TUnk7F0C4BA0::Unk7F0C5088(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pUnk24;
}

class TUnk7F0C5F14Val {
public:
    TINT m_iUnk00;
    TINT m_iUnk04;
};

struct TUnk7F0C5F14Comparator {
    static TINT Compare(TINT a, TINT b) { return a - b; }
};

typedef T2Map<TINT, TUnk7F0C5F14Val, TUnk7F0C5F14Comparator> TUnk7F0C5F14Map;

template <>
TUnk7F0C5F14Map::Iterator TUnk7F0C5F14Map::End()
{
    return Tree::End();
}

template <>
T2RedBlackTree<TUnk7F0C5F14Map::Pair, TUnk7F0C5F14Map::Pair>::~T2RedBlackTree()
{
}

template <>
T2Map<TINT, TUnk7F0C5F14Val, TUnk7F0C5F14Comparator>::~T2Map()
{
}

template <>
T2RedBlackTree<TUnk7F0C5F14Map::Pair, TUnk7F0C5F14Map::Pair>::Iterator
T2RedBlackTree<TUnk7F0C5F14Map::Pair, TUnk7F0C5F14Map::Pair>::Insert(const TUnk7F0C5F14Map::Pair &a_rValue)
{
    Node *pNode = m_pAllocator->template New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        if (TUnk7F0C5F14Map::Pair::Compare(pCurrent->m_Value, a_rValue) > 0)
            pCurrent = static_cast<Node *>(pCurrent->m_pLeft);
        else
            pCurrent = static_cast<Node *>(pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || TUnk7F0C5F14Map::Pair::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

class TUnk7F0C6010;
class TUnk7F0C6710;
class TUnk7F0C603C;
class TUnk7F0C6048;
class TUnk7F0C6058;

template <>
TBOOL T2DList<TUnk7F0C6010>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
TBOOL T2DList<TUnk7F0C6710>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
TINT TStack<TUnk7F0C603C *, 128>::Count() const
{
    return m_iTop + 1;
}

template <>
TUnk7F0C6048 *&TStack<TUnk7F0C6048 *, 128>::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <>
void TStack<TUnk7F0C6058 *, 128>::Reset()
{
    m_iTop = -1;
}
