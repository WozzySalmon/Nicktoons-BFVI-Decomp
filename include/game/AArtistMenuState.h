#ifndef GAME_AARTISTMENUSTATE_H
#define GAME_AARTISTMENUSTATE_H

#include "game/ABaseMenuState.h"

class AArtistMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen
    enum {
        CHOICE_Act1,
        CHOICE_Act2,
        CHOICE_Act3,
        CHOICE_Bonus1,
        CHOICE_Bonus2
    };

    virtual ~AArtistMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    AArtistMenuState();
};

#endif
