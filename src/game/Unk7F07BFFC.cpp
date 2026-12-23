#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "toshi/T2DList.h"
#include "toshi/TStack.h"
#include "game/TUnk7F081788.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F07DB04.h"

template <>
T2DList<TUnk7F082750>::Iterator T2DList<TUnk7F082750>::Begin() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(m_oRoot.m_pNext));
}

template <>
T2DList<TUnk7F082750>::Iterator T2DList<TUnk7F082750>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

struct TUnk7F07DDACItem {
    TFLOAT m_fUnk00;
    void *m_pUnk04;
};

template <>
TINT TStack<TUnk7F07DDACItem, 64>::Count() const
{
    return m_iTop + 1;
}

template <>
TUnk7F07DDACItem &TStack<TUnk7F07DDACItem, 64>::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <>
T2Vector<TUnk7F081930Item, 256>::Iterator T2Vector<TUnk7F081930Item, 256>::Begin()
{
    return Iterator(0, this);
}

template <>
T2Vector<TUnk7F081930Item, 256>::Iterator T2Vector<TUnk7F081930Item, 256>::End()
{
    return Iterator(m_iNumElements, this);
}

TUnk7F07DB04::TUnk7F07DB04() {}
TUnk7F07DB04::~TUnk7F07DB04() {}

template void T2DList<TUnk7F082750>::PushBack(TUnk7F082750 *);
