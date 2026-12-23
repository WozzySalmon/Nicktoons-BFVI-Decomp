#include <new>
#include "toshi/T2DList.h"
#include "game/TUnk7F077878.h"
#include "game/TUnk7F07A048.h"
#include "game/TUnk7F07A97C.h"

template <>
T2DList<TUnk7F07A048>::Iterator T2DList<TUnk7F07A048>::Begin() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(m_oRoot.m_pNext));
}

template <>
TBOOL T2DList<TUnk7F07A048>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
TUINT T2DList<TUnk7F07A048>::Size() const
{
    return T2GenericDList::Size();
}

template void T2DList<TUnk7F07A048>::PushBack(TUnk7F07A048 *);
template void T2DList<TUnk7F07A048>::InsertAfter(TUnk7F07A048 *);

void TUnk7F077878::Unk7F07A8F4(TUINT32 a_uiVal) { m_uiUnk00 = a_uiVal; }

TINT TUnk7F07A97C::Unk0() { return 0; }

TINT TUnk7F07A97C::Unk1() { return 0; }

TINT TUnk7F07A97C::Unk2() { return 0; }

TINT TUnk7F07A97C::Unk3() { return 0; }

TINT TUnk7F07A97C::Unk4() { return 0; }

void TUnk7F07A97C::Unk5() {}

void TUnk7F07A97C::Unk7() {}
