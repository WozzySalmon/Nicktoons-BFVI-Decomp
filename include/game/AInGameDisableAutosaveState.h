#ifndef GAME_AINGAMEDISABLEAUTOSAVESTATE_H
#define GAME_AINGAMEDISABLEAUTOSAVESTATE_H

#include "game/ABaseMenuState.h"

// Says that autosave is now off.
class AInGameDisableAutosaveState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AInGameDisableAutosaveState();
    virtual ~AInGameDisableAutosaveState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TINT m_iGoBackOnLeave; // 0x15CC: whether to call GoBack on leaving
};

#endif
