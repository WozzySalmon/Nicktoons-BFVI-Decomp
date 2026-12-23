#ifndef GAME_ANOUSEDSLOTSMENUSTATE_H
#define GAME_ANOUSEDSLOTSMENUSTATE_H

#include "game/ABaseMenuState.h"

class ANoUsedSlotsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ANoUsedSlotsMenuState();
    virtual ~ANoUsedSlotsMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
};

#endif
