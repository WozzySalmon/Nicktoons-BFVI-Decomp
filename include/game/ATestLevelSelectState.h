#ifndef GAME_ATESTLEVELSELECTSTATE_H
#define GAME_ATESTLEVELSELECTSTATE_H

#include "game/ABaseMenuState.h"

class ATestLevelSelectState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ATestLevelSelectState();
    virtual ~ATestLevelSelectState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
