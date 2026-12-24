#ifndef GAME_ADEBUGMENUSTATE_H
#define GAME_ADEBUGMENUSTATE_H

#include "game/ABaseMenuState.h"

// The menu with the level select, the test level select and the main menu.
// Code in game/Unk7F043934.cpp.
class ADebugMenuState : public ABaseMenuState {
public:
    ADebugMenuState();
    virtual ~ADebugMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
