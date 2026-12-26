#ifndef GAME_ADEBUGMENUSTATE_H
#define GAME_ADEBUGMENUSTATE_H

#include "game/ABaseMenuState.h"

// The menu with the level select, the test level select and the main menu.
// Code in game/ADebugMenuState.cpp.
class ADebugMenuState : public ABaseMenuState {
public:
    // m_iChosen
    enum {
        CHOICE_LevelSelect,
        CHOICE_TestLevelSelect,
        CHOICE_MainMenu
    };

    ADebugMenuState();
    virtual ~ADebugMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
