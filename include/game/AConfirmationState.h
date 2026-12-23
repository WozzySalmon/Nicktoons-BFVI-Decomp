#ifndef GAME_ACONFIRMATIONSTATE_H
#define GAME_ACONFIRMATIONSTATE_H

#include "game/ABaseMenuState.h"
#include "game/TUnk80135098.h"

// Asks a question with two answers: 1 or 2 goes to the caller's variable
// (code in game/Unk7F03CF5C.cpp).
class AConfirmationState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AConfirmationState() TSTRIPPED; // only used inline
    AConfirmationState(void *a_pQuestion, void *a_pYes, void *a_pNo, TINT *a_pAnswer, TBOOL a_bInGame);
    virtual ~AConfirmationState();

    virtual TBOOL Unk7F045AFC() { return TTRUE; }
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT Unk7F045B0C() { return TTRUE; }

    void Unk7F03D2F0(const TUnk80135098Controller &a_rcController);

    TINT *m_pAnswer;           // 0x15CC
    void *m_pQuestion;         // 0x15D0
    void *m_pYes;              // 0x15D4
    void *m_pNo;               // 0x15D8
    TBOOL m_bInGame;           // 0x15DC
    TUnk80135098Controller m_oController; // 0x15E0: whose controller may answer
};

inline AConfirmationState::AConfirmationState() {}

#endif
