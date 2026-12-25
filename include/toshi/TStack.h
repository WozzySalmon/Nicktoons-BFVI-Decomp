#ifndef TOSHI_TSTACK_H
#define TOSHI_TSTACK_H

#include "toshi/Defines.h"

// Toshi's fixed stack (OpenBarnyard's TStack): the top index, then C items.
// This game's version keeps item 0 unused at the bottom: Push increments the
// top before storing, and Pop stops at 0. The members are instantiated out of
// line in the unit that uses a given TStack.
template <class T, TINT C>
class TStack {
public:
    TStack() : m_iTop(0) {}
    // The pools start empty at -1 (game/AModelManager.cpp).
    TStack(TINT a_iTop) : m_iTop(a_iTop) {}

    void Push(const T &a_rItem);
    T &Pop();
    TBOOL IsEmpty() const;
    T &Top();
    // True when the stack holds C - 2 items (the pools check it before Push).
    TBOOL IsFull() const;
    // OpenBarnyard's Count() and AtUnsafe(): the number of items and the
    // slot at an index (public and out of line here: APropStamper walks a
    // collision cache's stack with them).
    TINT Count() const;
    T &AtUnsafe(TINT a_iIndex);
    T &operator[](TINT a_iIndex) { return AtUnsafe(a_iIndex); }
    void Reset();

    TINT m_iTop;   // 0x0
    T m_aItems[C]; // 0x4
};

// Generic for the collision world's list of hits (game/ACollisionManager2.cpp).
template <class T, TINT C>
void TStack<T, C>::Push(const T &a_rItem)
{
    m_iTop++;
    if (m_iTop < C)
        m_aItems[m_iTop] = a_rItem;
}

template <class T, TINT C>
TINT TStack<T, C>::Count() const
{
    return m_iTop + 1;
}

template <class T, TINT C>
T &TStack<T, C>::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <class T, TINT C>
void TStack<T, C>::Reset()
{
    m_iTop = -1;
}

#endif
