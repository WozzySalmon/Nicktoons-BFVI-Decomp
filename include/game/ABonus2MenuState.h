#ifndef GAME_ABONUS2MENUSTATE_H
#define GAME_ABONUS2MENUSTATE_H

#include "game/ABaseMenuState.h"

class ABonus2MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen
    enum {
        CHOICE_Bonus9
    };

    ABonus2MenuState();
    virtual ~ABonus2MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
