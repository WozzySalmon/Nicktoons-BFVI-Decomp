// Seeded unit game/Unk7F14E714.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"

class TUnk7F14E714 {
public:
    TUINT32 Unk7F151C88() const __asm__("fn_7F151C88");
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
    TUINT32 m_uiUnk08;
};

TUINT32 TUnk7F14E714::Unk7F151C88() const { return m_uiUnk08; }

#include "toshi/T2DList.h"
#include "toshi/T2Vector.h"
#include "toshi/T2DynamicVector.h"

class AAINode;
class AAILink;

struct AStarNode : public T2DList<AStarNode>::Node {
    AAINode *m_pNode;
    void *m_pParent;
    TFLOAT m_fCost;
};

class AAINetwork {
public:
    struct SegmentEntry : public T2DList<SegmentEntry>::Node {
        ~SegmentEntry() {}
    };

    void Unk7F150830(TFLOAT a_fDeltaTime);
};

class AAINodeHash {
public:
    struct NodeRef {
        AAINode *m_pNode;
        TFLOAT m_fDistSq;
    };
};

// The local entity subclass created by fn_7F150914 (0xb0 bytes).
class TUnk7F150914 {
public:
    TUINT8 m_aUnk00[0xA4];
    void *m_pUnkA4;
    void *Unk7F151EDC();
};

void AAINetwork::Unk7F150830(TFLOAT a_fDeltaTime)
{
}

void *TUnk7F150914::Unk7F151EDC()
{
    return m_pUnkA4;
}

template <>
TBOOL T2DList<AStarNode>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
T2DList<AStarNode>::Iterator::Iterator(const T2DList *a_pList)
    : m_pNode(a_pList->m_oRoot.m_pNext)
{
}

template T2DList<AStarNode>::Iterator::Iterator(T2GenericDList::Node *a_pNode);

template <>
T2DList<AAINetwork::SegmentEntry>::Iterator::Iterator(const T2DList *a_pList)
    : m_pNode(a_pList->m_oRoot.m_pNext)
{
}

template T2DList<AAINetwork::SegmentEntry>::Iterator::Iterator(T2GenericDList::Node *a_pNode);

template <>
T2Vector<AAINodeHash::NodeRef, 500>::Iterator::Iterator(T2Vector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

template <>
TBOOL T2DynamicVector<AAILink *>::IsEmpty() const
{
    return m_iNumElements == 0;
}

template <>
void T2DynamicVector<AAILink *>::PopBack()
{
    m_iNumElements--;
}

class TUnk7F0C4B38 {
public:
    TUnk7F0C4B38(void *a_pOwner) __asm__("fn_7F0C4B38");
    virtual ~TUnk7F0C4B38();
    virtual void Unk7F0C4B8C() __asm__("Unk7F0C4B8C__12TUnk7F0C4B38");
    virtual void Unk7F0C4B90() __asm__("Unk7F0C4B90__12TUnk7F0C4B38");
    virtual TUINT32 Unk7F0C4B94() const __asm__("fn_7F0C4B94");
    virtual void Unk7F0C4B9C() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");

    void *m_pOwner;    // 0x0
    TUINT32 m_uiUnk04; // 0x4
};

class TUnk7F1462A8Item : public T2DList<TUnk7F1462A8Item>::Node {};

class TUnk7F0C6710 : public TUnk7F1462A8Item {};

class TUnk7F152F7C : public TUnk7F0C4B38 {
public:
    TUnk7F152F7C(void *a_pOwner);
    virtual ~TUnk7F152F7C();

    T2DList<TUnk7F0C6710> m_oList; // 0xC
};

TUnk7F152F7C::TUnk7F152F7C(void *a_pOwner) : TUnk7F0C4B38(a_pOwner) {}
