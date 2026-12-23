// The buttons of the game's actions on the GameCube.
#include <new>
#include "game/TUnk7F00AB2C.h"
#include "toshi/TInputDeviceController.h"

typedef TUnk7F00AB2C::Buttons Buttons;
typedef TUnk7F00AB2C::ActionMap ActionMap;
typedef TUnk7F00AB2C::ActionMap::Tree ActionTree;
typedef TUnk7F00AB2C::TextMap TextMap;
typedef TUnk7F00AB2C::TextMap::Tree TextTree;

template <> void Buttons::PushBack(const TINT &a_rItem);
template <> ActionTree::Iterator ActionTree::Insert(const ActionMap::Pair &a_rcValue);
template <> ActionMap::Iterator ActionMap::Insert(const TINT &a_rcAction, const Buttons &a_rcButtons);
template <> void Buttons::Clear();
template <> TextTree::Iterator TextTree::Insert(const TextMap::Pair &a_rcValue);
template <> TextMap::Iterator TextMap::Insert(const TINT &a_rcButton, const TINT &a_rcText);

void TUnk7F00AB2C::CreateActions()
{
    Buttons oButtons;

    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    m_oActions0.Insert(0, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions0.Insert(1, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_UP);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_UP);
    m_oActions0.Insert(2, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_DOWN);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_DOWN);
    m_oActions0.Insert(3, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_LEFT);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_LEFT);
    m_oActions0.Insert(4, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_RIGHT);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_RIGHT);
    m_oActions0.Insert(5, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_LEFT_1);
    m_oActions0.Insert(9, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_1);
    m_oActions0.Insert(8, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_START);
    m_oActions0.Insert(6, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_2);
    m_oActions0.Insert(18, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_1);
    m_oActions0.Insert(19, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_LEFT);
    m_oActions0.Insert(20, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_2);
    m_oActions1.Insert(18, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_START);
    m_oActions2.Insert(6, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_START);
    m_oActions2.Insert(16, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_2);
    m_oActions2.Insert(7, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions2.Insert(12, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_4);
    m_oActions2.Insert(13, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    m_oActions2.Insert(14, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_1);
    m_oActions2.Insert(15, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_1);
    m_oActions2.Insert(11, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions2.Insert(17, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_2);
    m_oActions2.Insert(18, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_1);
    m_oActions2.Insert(19, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_LEFT);
    m_oActions2.Insert(20, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_RIGHT);
    m_oActions2.Insert(21, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_START);
    m_oActions3.Insert(32, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_START);
    m_oActions4.Insert(1, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions5.Insert(37, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_4);
    m_oActions5.Insert(38, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    m_oActions5.Insert(0, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_1);
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_4);
    m_oActions6.Insert(0, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_UP);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_UP);
    m_oActions6.Insert(2, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_DOWN);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_DOWN);
    m_oActions6.Insert(3, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions7.Insert(39, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_START);
    m_oActions7.Insert(40, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_LEFT_1);
    m_oActions8.Insert(41, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_1);
    m_oActions8.Insert(42, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    m_oActions8.Insert(0, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions8.Insert(1, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::VIRTSTK_DPAD);
    m_oActions0.Insert(43, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_UP);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_UP);
    m_oActions9.Insert(2, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_DOWN);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_DOWN);
    m_oActions9.Insert(3, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_LEFT);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_LEFT);
    m_oActions9.Insert(4, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_RIGHT);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_RIGHT);
    m_oActions9.Insert(5, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_1);
    m_oActions9.Insert(45, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::STICK_LEFT);
    m_oActions9.Insert(44, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    m_oActions9.Insert(0, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions9.Insert(46, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_4);
    m_oActions9.Insert(1, oButtons);
}

void TUnk7F00AB2C::CreateTexts()
{
    m_oTexts.Insert(TInputDeviceController::BUTTON_DPAD_UP, 429).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_DPAD_RIGHT, 430).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_DPAD_DOWN, 431).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_DPAD_LEFT, 432).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_SELECT, 433).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_START, 434).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_STICK_LEFT, 435).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_STICK_RIGHT, 436).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_CONTEXT_1, 437).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_CONTEXT_2, 438).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_CONTEXT_3, 439).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_CONTEXT_4, 440).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_SHOULDER_LEFT_1, 441).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_SHOULDER_LEFT_2, 442).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_SHOULDER_RIGHT_1, 443).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_SHOULDER_RIGHT_2, 444).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_LEFT_UP, 445).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_LEFT_RIGHT, 446).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_LEFT_DOWN, 447).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_LEFT_LEFT, 448).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_RIGHT_UP, 449).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_RIGHT_RIGHT, 450).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_RIGHT_DOWN, 451).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_RIGHT_LEFT, 452).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTSTK_DPAD, 456).GetNode();
    m_oTexts.Insert(TInputDeviceController::STICK_LEFT, 453).GetNode();
    m_oTexts.Insert(TInputDeviceController::STICK_RIGHT, 454).GetNode();
}

template <> void Buttons::PushBack(const TINT &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <> ActionTree::Iterator ActionTree::Insert(const ActionMap::Pair &a_rcValue)
{
    Node *pNode = m_pAllocator->New<Node>(a_rcValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        if (ActionMap::Pair::Compare(pCurrent->m_Value, a_rcValue) > 0)
            pCurrent = static_cast<Node *>(pCurrent->m_pLeft);
        else
            pCurrent = static_cast<Node *>(pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || ActionMap::Pair::Compare(pInsertTo->m_Value, a_rcValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template <> ActionMap::Iterator ActionMap::Insert(const TINT &a_rcKey, const Buttons &a_rcValue)
{
    return Tree::Insert(Pair(a_rcKey, a_rcValue));
}

template <> void Buttons::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        m_aItems[i] = TINT();
    m_iNumElements = 0;
}

template <> TextTree::Iterator TextTree::Insert(const TextMap::Pair &a_rcValue)
{
    Node *pNode = m_pAllocator->New<Node>(a_rcValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        if (TextMap::Pair::Compare(pCurrent->m_Value, a_rcValue) > 0)
            pCurrent = static_cast<Node *>(pCurrent->m_pLeft);
        else
            pCurrent = static_cast<Node *>(pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || TextMap::Pair::Compare(pInsertTo->m_Value, a_rcValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template <> TextMap::Iterator TextMap::Insert(const TINT &a_rcKey, const TINT &a_rcValue)
{
    return Tree::Insert(Pair(a_rcKey, a_rcValue));
}
