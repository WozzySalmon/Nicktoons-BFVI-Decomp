#ifndef GAME_ABONUSLEVELOBJECTIVEMENUSTATE_H
#define GAME_ABONUSLEVELOBJECTIVEMENUSTATE_H

#include "game/ABaseMenuState.h"

class ABonusLevelObjectiveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonusLevelObjectiveMenuState();
    virtual ~ABonusLevelObjectiveMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    ABaseMenuState *m_pNextState; // 0x15CC: the state to enter after this one
    TINT m_iNextStateArgument;            // 0x15D0: its number
};

#endif
