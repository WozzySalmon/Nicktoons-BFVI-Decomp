#ifndef GAME_ABONUS1MENUSTATE_H
#define GAME_ABONUS1MENUSTATE_H

#include "game/ABaseMenuState.h"

class ABonus1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonus1MenuState();
    virtual ~ABonus1MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
