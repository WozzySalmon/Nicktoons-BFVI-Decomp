#ifndef GAME_ABASEMENUSTATE_H
#define GAME_ABASEMENUSTATE_H

#include "game/AGameState.h"
#include "game/AInputHelper.h"
#include "game/AButtonPromptBar.h"
#include "game/AGUIMenu.h"
#include "game/T2GUIElement.h"

// The base of every menu screen's state (0x15CC bytes).
class ABaseMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    ABaseMenuState();
    virtual ~ABaseMenuState();
    virtual void Unk7F045AF8();
    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval();
    virtual TINT GetMenuID() { return m_iUnk15C8; }

    void SetChosenEntry(TINT a_iState);
    // Goes back to the menu before this one.
    void GoBack();
    void ShowButtonPrompts(TBOOL a_bUnk);
    void PlaceButtonPrompts(TINT a_iArg1, TINT a_iArg2, TFLOAT a_fArg3, TFLOAT a_fArg4);
    void Enter(TINT a_iArg) __asm__("Enter__14ABaseMenuStatei");
    TBOOL Unk7F0453F4(TFLOAT a_fDeltaTime) __asm__("OnUpdate__10AGameStatef");

    AGUIMenu m_oUnk2C;   // 0x2C: the list of texts
    AButtonPromptBar m_oUnk290;  // 0x290: the button prompts
    TINT m_iUnk159C;         // 0x159C: the entry chosen, or -1
    AInputHelper m_oUnk15A0; // 0x15A0
    TINT m_iUnk15C0;         // 0x15C0
    TINT m_iUnk15C4;         // 0x15C4
    TINT m_iUnk15C8;         // 0x15C8: the menu's number
};

#endif
