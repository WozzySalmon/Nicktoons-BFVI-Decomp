#ifndef GAME_AACT1MENUSTATE_H
#define GAME_AACT1MENUSTATE_H

#include "game/ABaseMenuState.h"

class AAct1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen: the levels, as their buttons name them
    enum {
        CHOICE_Hub,
        CHOICE_Sandbar,
        CHOICE_CliffShip,
        CHOICE_ShoreSurvivor,
        CHOICE_CrabTown,
        CHOICE_BossCarapace
    };

    AAct1MenuState();
    virtual ~AAct1MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL CloseWithParent();
};

#endif
