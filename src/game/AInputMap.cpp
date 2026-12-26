// The buttons of the game's actions.
#include <new>
#include "game/AInputMap.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"

typedef AInputMap::ActionMap ActionMap;
typedef AInputMap::ActionMap::Tree ActionTree;
typedef AInputMap::TextMap TextMap;
typedef AInputMap::TextMap::Tree TextTree;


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

AInputMap::AInputMap()
    : m_oActions0(&g_oGlobalAllocator), m_oActions1(&g_oGlobalAllocator), m_oActions2(&g_oGlobalAllocator), m_oActions3(&g_oGlobalAllocator),
      m_oActions4(&g_oGlobalAllocator), m_oActions5(&g_oGlobalAllocator), m_oActions6(&g_oGlobalAllocator), m_oActions7(&g_oGlobalAllocator),
      m_oActions8(&g_oGlobalAllocator), m_oActions9(&g_oGlobalAllocator), m_oTexts(&g_oGlobalAllocator)
{
    CreateActions();
    CheckActions();
    CreateTexts();
}

AInputMap::~AInputMap()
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

ActionMap *AInputMap::GetActions(TINT a_iMode)
{
    switch (a_iMode) {
    case CONTEXT_Menu:
        return &m_oActions0;
    case CONTEXT_Game:
        return &m_oActions2;
    case CONTEXT_Unused1:
        return &m_oActions1;
    case CONTEXT_Movie:
        return &m_oActions3;
    case CONTEXT_SplashScreen:
        return &m_oActions4;
    case CONTEXT_Art:
        return &m_oActions5;
    case CONTEXT_Credits:
        return &m_oActions6;
    case CONTEXT_FrontEndMovie:
        return &m_oActions7;
    case CONTEXT_Pages:
        return &m_oActions8;
    case CONTEXT_CheatEntry:
        return &m_oActions9;
    default:
        return TNULL;
    }
}

TINT AInputMap::GetText(ActionMap *a_pActions, TINT a_iAction)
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
void AInputMap::CheckActions()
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
