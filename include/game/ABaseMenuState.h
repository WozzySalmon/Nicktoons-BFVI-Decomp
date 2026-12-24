#ifndef GAME_ABASEMENUSTATE_H
#define GAME_ABASEMENUSTATE_H

#include "game/AGameState.h"
#include "game/AInputHelper.h"
#include "game/TUnk7F0694B0.h"
#include "game/TUnk7F06B4D4.h"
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
    virtual TINT Unk7F045174() { return m_iUnk15C8; }

    void Unk7F044C88(TINT a_iState);
    // Goes back to the menu before this one.
    void Unk7F044DEC();
    void Unk7F044EFC(TBOOL a_bUnk);
    void Unk7F044FA8(TINT a_iArg1, TINT a_iArg2, TFLOAT a_fArg3, TFLOAT a_fArg4);
    void Unk7F050CE4(TINT a_iArg) __asm__("Unk7F050CE4__14ABaseMenuStatei");
    TBOOL Unk7F0453F4(TFLOAT a_fDeltaTime) __asm__("OnUpdate__10AGameStatef");

    TUnk7F06B4D4 m_oUnk2C;   // 0x2C: the list of texts
    TUnk7F0694B0 m_oUnk290;  // 0x290: the button prompts
    TINT m_iUnk159C;         // 0x159C: the entry chosen, or -1
    AInputHelper m_oUnk15A0; // 0x15A0
    TINT m_iUnk15C0;         // 0x15C0
    TINT m_iUnk15C4;         // 0x15C4
    TINT m_iUnk15C8;         // 0x15C8: the menu's number
};

#endif
