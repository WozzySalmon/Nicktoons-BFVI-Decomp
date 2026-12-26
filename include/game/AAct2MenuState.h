#ifndef GAME_AACT2MENUSTATE_H
#define GAME_AACT2MENUSTATE_H

#include "game/ABaseMenuState.h"

class AAct2MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen: the levels, as their buttons name them
    enum {
        CHOICE_Hub,
        CHOICE_RuinForest,
        CHOICE_VegTown,
        CHOICE_BossCabbage
    };

    AAct2MenuState();
    virtual ~AAct2MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL CloseWithParent();
};

#endif
