#ifndef GAME_AACT3MENUSTATE_H
#define GAME_AACT3MENUSTATE_H

#include "game/ABaseMenuState.h"

class AAct3MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen: the levels, as their buttons name them
    enum {
        CHOICE_Hub,
        CHOICE_VolcanicAscent,
        CHOICE_BossVortex
    };

    AAct3MenuState();
    virtual ~AAct3MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL CloseWithParent();
};

#endif
