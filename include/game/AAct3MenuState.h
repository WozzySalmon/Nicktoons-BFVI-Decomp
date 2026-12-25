#ifndef GAME_AACT3MENUSTATE_H
#define GAME_AACT3MENUSTATE_H

#include "game/ABaseMenuState.h"

class AAct3MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AAct3MenuState();
    virtual ~AAct3MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL CloseWithParent();
};

#endif
