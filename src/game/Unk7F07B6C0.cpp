#include <new>
#include "game/TUnk7F07B414.h"

template <>
TBOOL TStack<TUnk7F07B414Hits *, 32>::IsEmpty() const
{
    return m_iTop < 0;
}

template <>
TINT TStack<TUnk7F07B414Hits *, 32>::Count() const
{
    return m_iTop + 1;
}

template <>
TUnk7F07B414Hits *&TStack<TUnk7F07B414Hits *, 32>::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <>
TUnk7F07B414Hits *&TStack<TUnk7F07B414Hits *, 32>::Top()
{
    return m_aItems[m_iTop];
}

template <>
TUnk7F07B414Hits *&TStack<TUnk7F07B414Hits *, 32>::Pop()
{
    return m_aItems[m_iTop--];
}

template <>
TBOOL TStack<TUnk7F07B414Hits *, 32>::IsFull() const
{
    return m_iTop > 30;
}

template <>
void TStack<TUnk7F07B414Hits *, 32>::Push(TUnk7F07B414Hits *const &a_rItem)
{
    m_iTop++;
    if (m_iTop < 32)
        m_aItems[m_iTop] = a_rItem;
}

