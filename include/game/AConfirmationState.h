#ifndef GAME_ACONFIRMATIONSTATE_H
#define GAME_ACONFIRMATIONSTATE_H

#include "game/ABaseMenuState.h"
#include "game/AInputManager2.h"

// Asks a question with two answers: 1 or 2 goes to the caller's variable
// (code in game/AConfirmationState.cpp).
class AConfirmationState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AConfirmationState() TSTRIPPED; // only used inline
    AConfirmationState(const TWCHAR *a_pQuestion, const TWCHAR *a_pYes, const TWCHAR *a_pNo, TINT *a_pAnswer, TBOOL a_bInGame);
    virtual ~AConfirmationState();

    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval() { return TTRUE; }

    void SetController(const AInputDeviceHandle &a_rcController);

    TINT *m_pAnswer;           // 0x15CC
    const TWCHAR *m_pQuestion;         // 0x15D0
    const TWCHAR *m_pYes;              // 0x15D4
    const TWCHAR *m_pNo;               // 0x15D8
    TBOOL m_bInGame;           // 0x15DC
    AInputDeviceHandle m_oController; // 0x15E0: whose controller may answer
};

inline AConfirmationState::AConfirmationState() {}

#endif
