#ifndef GAME_ABONUS1MENUSTATE_H
#define GAME_ABONUS1MENUSTATE_H

#include "game/ABaseMenuState.h"

class ABonus1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen
    enum {
        CHOICE_Bonus1,
        CHOICE_Bonus2,
        CHOICE_Bonus3,
        CHOICE_Bonus4,
        CHOICE_Bonus5,
        CHOICE_Bonus6
    };

    ABonus1MenuState();
    virtual ~ABonus1MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
