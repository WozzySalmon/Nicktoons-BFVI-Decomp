// The buttons of the game's actions.
#include <new>
#include "game/TUnk7F00AB2C.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"

typedef TUnk7F00AB2C::ActionMap ActionMap;
typedef TUnk7F00AB2C::ActionMap::Tree ActionTree;
typedef TUnk7F00AB2C::TextMap TextMap;
typedef TUnk7F00AB2C::TextMap::Tree TextTree;

extern T2GlobalAllocator lbl_80136388;

template <> ActionTree::T2RedBlackTree(T2Allocator *a_pAllocator);
template <> ActionTree::~T2RedBlackTree();
template <> ActionMap::T2Map(T2Allocator *a_pAllocator);
template <> ActionMap::~T2Map();
template <> TextTree::T2RedBlackTree(T2Allocator *a_pAllocator);
template <> TextTree::~T2RedBlackTree();
template <> TextMap::T2Map(T2Allocator *a_pAllocator);
template <> TextMap::~T2Map();
template <> ActionMap::Iterator ActionMap::Begin();
template <> void ActionTree::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd);
template <> void ActionMap::Clear();
template <> TextMap::Iterator TextMap::Begin();
template <> TextMap::Iterator TextMap::End();
template <> void TextTree::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd);
template <> void TextMap::Clear();

TUnk7F00AB2C::TUnk7F00AB2C()
    : m_oActions0(&lbl_80136388), m_oActions1(&lbl_80136388), m_oActions2(&lbl_80136388), m_oActions3(&lbl_80136388),
      m_oActions4(&lbl_80136388), m_oActions5(&lbl_80136388), m_oActions6(&lbl_80136388), m_oActions7(&lbl_80136388),
      m_oActions8(&lbl_80136388), m_oActions9(&lbl_80136388), m_oTexts(&lbl_80136388)
{
    CreateActions();
    CheckActions();
    CreateTexts();
}

TUnk7F00AB2C::~TUnk7F00AB2C()
{
    m_oActions0.Clear();
    m_oActions1.Clear();
    m_oActions2.Clear();
    m_oActions3.Clear();
    m_oActions4.Clear();
    m_oActions5.Clear();
    m_oActions6.Clear();
    m_oActions7.Clear();
    m_oActions8.Clear();
    m_oActions9.Clear();
    m_oTexts.Clear();
}

ActionMap *TUnk7F00AB2C::GetActions(TINT a_iMode)
{
    switch (a_iMode) {
    case 0:
        return &m_oActions0;
    case 2:
        return &m_oActions2;
    case 1:
        return &m_oActions1;
    case 3:
        return &m_oActions3;
    case 4:
        return &m_oActions4;
    case 5:
        return &m_oActions5;
    case 6:
        return &m_oActions6;
    case 7:
        return &m_oActions7;
    case 8:
        return &m_oActions8;
    case 9:
        return &m_oActions9;
    default:
        return TNULL;
    }
}

TINT TUnk7F00AB2C::GetText(ActionMap *a_pActions, TINT a_iAction)
{
    ActionMap::Iterator it = a_pActions->Find(a_iAction);
    if (it != a_pActions->End()) {
        Buttons oButtons = it->GetSecond();
        Buttons::Iterator itButton = oButtons.Begin();
        TextMap::Iterator itText = m_oTexts.Find(itButton.Value());
        return itText->m_Second;
    }
    return -1;
}

// It was checked that no action is in a mode twice.
void TUnk7F00AB2C::CheckActions()
{
    for (TINT i = 0; i < NUM_MODES; i++) {
        ActionMap *pActions = GetActions(i);
        ActionMap::Iterator it = pActions->Begin();
        ActionMap::Iterator itEnd = pActions->End();
        ActionMap::Iterator itOther = it;
        for (; it != itEnd; ++it) {
            itOther = it;
            ++itOther;
            if (itOther != itEnd) {
                for (; itOther != itEnd; ++itOther) {
                }
            }
        }
    }
}

template <> ActionTree::T2RedBlackTree(T2Allocator *a_pAllocator) : T2GenericRedBlackTree(a_pAllocator)
{
}

template <> ActionTree::~T2RedBlackTree()
{
}

template <> ActionMap::T2Map(T2Allocator *a_pAllocator) : Tree(a_pAllocator)
{
}

template <> ActionMap::~T2Map()
{
}

template <> TextTree::T2RedBlackTree(T2Allocator *a_pAllocator) : T2GenericRedBlackTree(a_pAllocator)
{
}

template <> TextTree::~T2RedBlackTree()
{
}

template <> TextMap::T2Map(T2Allocator *a_pAllocator) : Tree(a_pAllocator)
{
}

template <> TextMap::~T2Map()
{
}

template <> ActionMap::Iterator ActionMap::Begin()
{
    return Tree::Begin();
}

template <> void ActionTree::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.GetNode();
        ++it;
        Delete(pNode);
    }
}

template <> void ActionMap::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    this->DeleteNodes(&it, &end);
}

template <> TextMap::Iterator TextMap::Begin()
{
    return Tree::Begin();
}

template <> TextMap::Iterator TextMap::End()
{
    return Tree::End();
}

template <> void TextTree::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.GetNode();
        ++it;
        Delete(pNode);
    }
}

template <> void TextMap::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    this->DeleteNodes(&it, &end);
}
