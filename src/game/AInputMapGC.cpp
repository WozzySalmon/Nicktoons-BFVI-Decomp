// The buttons of the game's actions on the GameCube.
#include <new>
#include "game/ALocaleString.h"
#include "game/AInputMap.h"
#include "toshi/TInputDeviceController.h"

typedef AInputMap::Buttons Buttons;
typedef AInputMap::ActionMap ActionMap;
typedef AInputMap::ActionMap::Tree ActionTree;
typedef AInputMap::TextMap TextMap;
typedef AInputMap::TextMap::Tree TextTree;

template <> void Buttons::PushBack(const TINT &a_rItem);
template <> ActionTree::Iterator ActionTree::Insert(const ActionMap::Pair &a_rcValue);
template <> ActionMap::Iterator ActionMap::Insert(const TINT &a_rcAction, const Buttons &a_rcButtons);
template <> void Buttons::Clear();
template <> TextTree::Iterator TextTree::Insert(const TextMap::Pair &a_rcValue);
template <> TextMap::Iterator TextMap::Insert(const TINT &a_rcButton, const TINT &a_rcText);

void AInputMap::CreateActions()
{
    Buttons oButtons;

    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    m_oActions0.Insert(ACTION_Back, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions0.Insert(ACTION_Confirm, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_UP);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_UP);
    m_oActions0.Insert(ACTION_Up, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_DOWN);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_DOWN);
    m_oActions0.Insert(ACTION_Down, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_LEFT);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_LEFT);
    m_oActions0.Insert(ACTION_Left, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_RIGHT);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_RIGHT);
    m_oActions0.Insert(ACTION_Right, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_LEFT_1);
    m_oActions0.Insert(ACTION_PreviousPage, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_1);
    m_oActions0.Insert(ACTION_NextPage, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_START);
    m_oActions0.Insert(ACTION_Pause, oButtons);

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
    m_oActions2.Insert(ACTION_Pause, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_START);
    m_oActions2.Insert(ACTION_Join, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_2);
    m_oActions2.Insert(ACTION_Status, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions2.Insert(ACTION_Jump, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_4);
    m_oActions2.Insert(ACTION_Special, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    m_oActions2.Insert(ACTION_Attack, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_1);
    m_oActions2.Insert(ACTION_Use, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_1);
    m_oActions2.Insert(ACTION_Swap, oButtons);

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
    m_oActions3.Insert(ACTION_SkipMovie, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_START);
    m_oActions4.Insert(ACTION_Confirm, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions5.Insert(ACTION_NextPicture, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_4);
    m_oActions5.Insert(ACTION_PreviousPicture, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    m_oActions5.Insert(ACTION_Back, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_1);
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_4);
    m_oActions6.Insert(ACTION_Back, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_UP);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_UP);
    m_oActions6.Insert(ACTION_Up, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_DOWN);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_DOWN);
    m_oActions6.Insert(ACTION_Down, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions7.Insert(ACTION_SkipFrontEndMovie, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_START);
    m_oActions7.Insert(ACTION_SkipFrontEndMovieStart, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_LEFT_1);
    m_oActions8.Insert(ACTION_PagesLeft, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_SHOULDER_RIGHT_1);
    m_oActions8.Insert(ACTION_PagesRight, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    m_oActions8.Insert(ACTION_Back, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions8.Insert(ACTION_Confirm, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::VIRTSTK_DPAD);
    m_oActions0.Insert(ACTION_Move, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_UP);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_UP);
    m_oActions9.Insert(ACTION_Up, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_DOWN);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_DOWN);
    m_oActions9.Insert(ACTION_Down, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_LEFT);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_LEFT);
    m_oActions9.Insert(ACTION_Left, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_DPAD_RIGHT);
    oButtons.PushBack(TInputDeviceController::VIRTBTN_STICK_LEFT_RIGHT);
    m_oActions9.Insert(ACTION_Right, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_1);
    m_oActions9.Insert(ACTION_EraseNumber, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::STICK_LEFT);
    m_oActions9.Insert(ACTION_ChooseNumber, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_2);
    m_oActions9.Insert(ACTION_Back, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_3);
    m_oActions9.Insert(ACTION_AcceptCode, oButtons);

    oButtons.Clear();
    oButtons.PushBack(TInputDeviceController::BUTTON_CONTEXT_4);
    m_oActions9.Insert(ACTION_Confirm, oButtons);
}

void AInputMap::CreateTexts()
{
    m_oTexts.Insert(TInputDeviceController::BUTTON_DPAD_UP, ALocaleString::ControllerInput_button_dpad_up).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_DPAD_RIGHT, ALocaleString::ControllerInput_button_dpad_right).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_DPAD_DOWN, ALocaleString::ControllerInput_button_dpad_down).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_DPAD_LEFT, ALocaleString::ControllerInput_button_dpad_left).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_SELECT, ALocaleString::ControllerInput_button_select).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_START, ALocaleString::ControllerInput_button_start).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_STICK_LEFT, ALocaleString::ControllerInput_button_stick_left).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_STICK_RIGHT, ALocaleString::ControllerInput_button_stick_right).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_CONTEXT_1, ALocaleString::ControllerInput_button_context_1).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_CONTEXT_2, ALocaleString::ControllerInput_button_context_2).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_CONTEXT_3, ALocaleString::ControllerInput_button_context_3).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_CONTEXT_4, ALocaleString::ControllerInput_button_context_4).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_SHOULDER_LEFT_1, ALocaleString::ControllerInput_button_shoulder_left_1).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_SHOULDER_LEFT_2, ALocaleString::ControllerInput_button_shoulder_left_2).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_SHOULDER_RIGHT_1, ALocaleString::ControllerInput_button_shoulder_right_1).GetNode();
    m_oTexts.Insert(TInputDeviceController::BUTTON_SHOULDER_RIGHT_2, ALocaleString::ControllerInput_button_shoulder_right_2).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_LEFT_UP, ALocaleString::ControllerInput_virtbtn_stick_left_up).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_LEFT_RIGHT, ALocaleString::ControllerInput_virtbtn_stick_left_right).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_LEFT_DOWN, ALocaleString::ControllerInput_virtbtn_stick_left_down).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_LEFT_LEFT, ALocaleString::ControllerInput_virtbtn_stick_left_left).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_RIGHT_UP, ALocaleString::ControllerInput_virtbtn_stick_right_up).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_RIGHT_RIGHT, ALocaleString::ControllerInput_virtbtn_stick_right_right).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_RIGHT_DOWN, ALocaleString::ControllerInput_virtbtn_stick_right_down).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTBTN_STICK_RIGHT_LEFT, ALocaleString::ControllerInput_virtbtn_stick_right_left).GetNode();
    m_oTexts.Insert(TInputDeviceController::VIRTSTK_DPAD, ALocaleString::ControllerSymbol_Dpad).GetNode();
    m_oTexts.Insert(TInputDeviceController::STICK_LEFT, ALocaleString::ControllerInput_stick_left).GetNode();
    m_oTexts.Insert(TInputDeviceController::STICK_RIGHT, ALocaleString::ControllerInput_stick_right).GetNode();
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
