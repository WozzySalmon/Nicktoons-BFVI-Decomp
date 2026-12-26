#ifndef GAME_ABASEMENUSTATE_H
#define GAME_ABASEMENUSTATE_H

#include "game/AGameState.h"
#include "game/AInputHelper.h"
#include "game/AButtonPromptBar.h"
#include "game/AGUIMenu.h"
#include "toshi/T2GUIElement.h"
#include "game/AMenuIDs.h"

// The base of every menu screen's state (0x15CC bytes).
class ABaseMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    // The values of a choice between "On" and "Off"
    enum {
        VALUE_On,
        VALUE_Off
    };

    // m_iChosen, for the menus that ask a question; the others have their own
    enum {
        CHOICE_None = -1,
        CHOICE_Yes,
        CHOICE_No
    };

    ABaseMenuState();
    virtual ~ABaseMenuState();
    virtual void OnRender();
    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval();
    virtual TINT GetMenuID() { return m_iMenuID; }

    void SetChosenEntry(TINT a_iState);
    // Goes back to the menu before this one.
    void GoBack();
    void ShowButtonPrompts(TBOOL a_bHasBack);
    void PlaceButtonPrompts(TINT a_iSet, TINT a_iAnchor, TFLOAT a_fArg3, TFLOAT a_fArg4);
    void Enter(TINT a_iArg) __asm__("Enter__14ABaseMenuStatei");
    TBOOL AGameState_OnUpdate(TFLOAT a_fDeltaTime) __asm__("OnUpdate__10AGameStatef");

    AGUIMenu m_oMenu;   // 0x2C: the list of texts
    AButtonPromptBar m_oPrompts;  // 0x290: the button prompts
    TINT m_iChosen;         // 0x159C: the entry chosen, or -1
    AInputHelper m_oMenuInput; // 0x15A0
    TINT m_iNoBack;         // 0x15C0
    TINT m_iShowPrompts;         // 0x15C4
    TINT m_iMenuID;         // 0x15C8: the menu's number
};

#endif
