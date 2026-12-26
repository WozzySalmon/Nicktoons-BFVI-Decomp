#ifndef GAME_ATESTLEVELSELECTSTATE_H
#define GAME_ATESTLEVELSELECTSTATE_H

#include "game/ABaseMenuState.h"

class ATestLevelSelectState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen
    enum {
        CHOICE_OldTestLevel,
        CHOICE_TestLevel01,
        CHOICE_TestLevel02,
        CHOICE_TestLevel03,
        CHOICE_TestLevel04,
        CHOICE_TestLevel05
    };

    ATestLevelSelectState();
    virtual ~ATestLevelSelectState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
