// Unit 0x7F1733A0-0x7F173460: T2GenericDList's out-of-line functions, as in Nicktoons Unite!.

#include <new>
#include "toshi/T2DList.h"

void T2GenericDList::Node::InsertBefore(Node *a_pInsertBefore)
{
    m_pNext = a_pInsertBefore;
    m_pPrev = a_pInsertBefore->m_pPrev;
    a_pInsertBefore->m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void T2GenericDList::Node::InsertAfter(Node *a_pInsertAfter)
{
    m_pPrev = a_pInsertAfter;
    m_pNext = a_pInsertAfter->m_pNext;
    a_pInsertAfter->m_pNext = this;
    m_pNext->m_pPrev = this;
}

void T2GenericDList::Node::Remove()
{
    m_pPrev->m_pNext = m_pNext;
    m_pNext->m_pPrev = m_pPrev;
    m_pNext = this;
    m_pPrev = this;
}

void T2GenericDList::Clear()
{
    for (Node *pNode = m_oRoot.m_pNext; pNode != &m_oRoot; pNode = m_oRoot.m_pNext)
        pNode->Remove();
}

TUINT T2GenericDList::Size() const
{
    TUINT uiSize = 0;
    for (Node *pNode = m_oRoot.m_pNext; pNode != &m_oRoot; pNode = pNode->m_pNext)
        uiSize++;
    return uiSize;
}
