#ifndef GAME_AARTISTMENUSTATE_H
#define GAME_AARTISTMENUSTATE_H

#include "game/ABaseMenuState.h"

class AArtistMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AArtistMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    AArtistMenuState();
};

#endif
