#ifndef GAME_AINGAMEPOPUPSTATE_H
#define GAME_AINGAMEPOPUPSTATE_H

#include "game/ABaseMenuState.h"
#include "game/AInputHelper.h"

// A menu that says "InGame Reward PopUp" (0x15EC bytes). Code in
// game/AInGamePopUpState.cpp.
class AInGamePopUpState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AInGamePopUpState();
    virtual ~AInGamePopUpState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    AInputHelper m_oInput; // 0x15CC
};

#endif
