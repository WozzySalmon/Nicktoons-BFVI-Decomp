// The actions a menu waits for.
#include <new>
#include "game/AInputHelper.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TInputInterface.h"

typedef AInputHelper::EntryMap EntryMap;
typedef AInputHelper::EntryMap::Tree EntryTree;
typedef AInputHelper::Entries Entries;
typedef AInputMap::ActionMap ActionMap;
typedef AInputMap::Buttons Buttons;

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");
extern T2MemoryAllocator g_aPoolAllocators[2] __asm__("lbl_800ADA48");

template <> EntryTree::T2RedBlackTree(T2Allocator *a_pAllocator);
template <> EntryTree::~T2RedBlackTree();
template <> EntryMap::T2Map(T2Allocator *a_pAllocator);
template <> EntryMap::~T2Map();
template <> EntryMap::Iterator EntryMap::Begin();
template <> EntryMap::Iterator EntryMap::End();
template <> void EntryTree::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd);
template <> void EntryMap::Clear();
template <> ActionMap::Iterator ActionMap::End();
template <> Buttons::Iterator Buttons::Begin();
template <> Buttons::Iterator Buttons::End();
template <> void Entries::PushBack(const AInputHelperButton &a_rItem);
template <> EntryTree::Iterator EntryTree::Insert(const EntryMap::Pair &a_rValue);
template <> EntryMap::Iterator EntryMap::Insert(const TUINT &a_rKey, const Entries &a_rValue);
template <> TINT Entries::Size() const;

AInputHelper::AInputHelper() : m_iMode(ANY_MODE), m_oMap(&g_aPoolAllocators[0])
{
}

AInputHelper::~AInputHelper()
{
    m_oMap.Clear();
}

void AInputHelper::Destroy()
{
    m_oMap.Clear();
}

void AInputHelper::AddMapping(TINT a_iAction, TINT a_iPort, TBOOL a_bRepeat, TFLOAT a_fRepeatTime)
{
    AInputHelperButton oEntry;
    Entries oEntries;
    AInputManager2 *pInput = lbl_80135098;
    if (m_iMode == ANY_MODE)
        m_iMode = pInput->m_iContext;

    ActionMap *pActions = pInput->m_oActions.GetActions(pInput->m_iContext);
    ActionMap::Iterator it = pActions->Find(a_iAction);
    if (it != pActions->End()) {
        Buttons oButtons = it->GetSecond();
        Buttons::Iterator itButton = oButtons.Begin();
        Buttons::Iterator itEnd = oButtons.End();
        for (; itButton != itEnd; ++itButton) {
            oEntry.m_uiFlags = AInputHelperButton::FLAG_Down;
            if (a_bRepeat)
                oEntry.m_uiFlags |= AInputHelperButton::FLAG_Repeat;
            else
                oEntry.m_uiFlags &= ~AInputHelperButton::FLAG_Repeat;
            oEntry.m_fRepeatTime = a_fRepeatTime;
            oEntry.m_fTime = 0.0f;
            oEntry.m_iButton = itButton.Value();
            oEntries.PushBack(oEntry);
        }
    }
    m_oMap.Insert(MakeButtonDevice(a_iAction, a_iPort), oEntries);
}

TUINT AInputHelper::MakeButtonDevice(TUINT a_uiAction, TUINT a_uiPort)
{
    return (a_uiAction << 16) | a_uiPort;
}

void AInputHelper::GetInputButtonDevice(TUINT a_uiKey, TUINT &a_ruiAction, TUINT &a_ruiPort)
{
    a_ruiAction = a_uiKey >> 16;
    a_ruiPort = a_uiKey & 0xFFFF;
}

void AInputHelper::ResetJustDown()
{
    EntryMap::Iterator it = m_oMap.Begin();
    EntryMap::Iterator itEnd = m_oMap.End();
    for (; it != itEnd; ++it) {
        TUINT uiAction;
        TUINT uiPort;
        GetInputButtonDevice(it->m_First, uiAction, uiPort);
        Entries &rEntries = it->m_Second;
        TINT iCount = rEntries.Size();
        for (TINT i = 0; i < iCount; i++) {
            AInputHelperButton &rEntry = rEntries.m_aItems[i];
            rEntry.SetPressed(TFALSE);
            rEntry.SetDown(TTRUE);
        }
    }
}

void AInputHelper::Update(TFLOAT a_fDeltaTime)
{
    EntryMap::Iterator it = m_oMap.Begin();
    EntryMap::Iterator itEnd = m_oMap.End();
    for (; it != itEnd; ++it) {
        TUINT uiAction;
        TUINT uiPort;
        GetInputButtonDevice(it->m_First, uiAction, uiPort);
        Entries &rEntries = it->m_Second;
        TINT iCount = rEntries.Size();
        for (TINT i = 0; i < iCount; i++) {
            AInputHelperButton &rEntry = rEntries.m_aItems[i];
            rEntry.m_fTime += a_fDeltaTime;
            UpdateButtonInfo(rEntry, uiPort);
        }
    }
}

void AInputHelper::UpdateButtonInfo(TInputDevice *a_pDevice, AInputHelperButton &a_rEntry)
{
    TBOOL bDown = a_pDevice->IsDown(a_rEntry.m_iButton);
    if (m_iMode != lbl_80135098->m_iContext)
        bDown = TFALSE;

    a_rEntry.SetPressed(!a_rEntry.IsFlag(AInputHelperButton::FLAG_Down) && bDown == TTRUE);
    a_rEntry.SetDown(bDown);
    if (a_rEntry.IsFlag(AInputHelperButton::FLAG_Repeat) == TTRUE && bDown == TTRUE) {
        while (a_rEntry.m_fTime >= a_rEntry.m_fRepeatTime) {
            a_rEntry.m_fTime -= a_rEntry.m_fRepeatTime;
            a_rEntry.SetPressed(TTRUE);
        }
    } else {
        a_rEntry.m_fTime = 0.0f;
    }
}

TBOOL AInputHelper::IsJustDown(TINT a_iAction, TINT a_iPort)
{
    AInputManager2 *pInput = lbl_80135098;
    if (a_iPort != PORT_Any && !pInput->CheckIfValidDevice(pInput->GetControllerHandle(a_iPort)))
        return TFALSE;

    EntryMap::Iterator it = m_oMap.Find(MakeButtonDevice(a_iAction, a_iPort));
    if (it != m_oMap.End()) {
        Entries oEntries = it->GetSecond();
        TINT iCount = oEntries.Size();
        for (TINT i = 0; i < iCount; i++) {
            if (oEntries.At(i).IsFlag(AInputHelperButton::FLAG_Pressed))
                return TTRUE;
        }
    }
    return TFALSE;
}

template <> EntryTree::T2RedBlackTree(T2Allocator *a_pAllocator) : T2GenericRedBlackTree(a_pAllocator)
{
}

template <> EntryTree::~T2RedBlackTree()
{
}

template <> EntryMap::T2Map(T2Allocator *a_pAllocator) : Tree(a_pAllocator)
{
}

template <> EntryMap::~T2Map()
{
}

template <> EntryMap::Iterator EntryMap::Begin()
{
    return Tree::Begin();
}

template <> EntryMap::Iterator EntryMap::End()
{
    return Tree::End();
}

template <> void EntryTree::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.GetNode();
        ++it;
        Delete(pNode);
    }
}

template <> void EntryMap::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    this->DeleteNodes(&it, &end);
}

template <> ActionMap::Iterator ActionMap::End()
{
    return Tree::End();
}

template <> Buttons::Iterator Buttons::Begin()
{
    return Iterator(0, this);
}

template <> Buttons::Iterator Buttons::End()
{
    return Iterator(m_iNumElements, this);
}

template <> void Entries::PushBack(const AInputHelperButton &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <> EntryTree::Iterator EntryTree::Insert(const EntryMap::Pair &a_rValue)
{
    Node *pNode = m_pAllocator->New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        if (EntryMap::Pair::Compare(pCurrent->m_Value, a_rValue) > 0)
            pCurrent = static_cast<Node *>(pCurrent->m_pLeft);
        else
            pCurrent = static_cast<Node *>(pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || EntryMap::Pair::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template <> EntryMap::Iterator EntryMap::Insert(const TUINT &a_rKey, const Entries &a_rValue)
{
    return Tree::Insert(Pair(a_rKey, a_rValue));
}

template <> TINT Entries::Size() const
{
    return m_iNumElements;
}
