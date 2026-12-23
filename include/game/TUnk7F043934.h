#ifndef GAME_TUNK7F043934_H
#define GAME_TUNK7F043934_H

#include "game/ABaseMenuState.h"

// The menu with the level select, the test level select and the main menu.
// Code in game/Unk7F043934.cpp.
class TUnk7F043934 : public ABaseMenuState {
public:
    TUnk7F043934();
    virtual ~TUnk7F043934();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
