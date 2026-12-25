#ifndef GAME_AACT1MENUSTATE_H
#define GAME_AACT1MENUSTATE_H

#include "game/ABaseMenuState.h"

class AAct1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AAct1MenuState();
    virtual ~AAct1MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL CloseWithParent();
};

#endif
