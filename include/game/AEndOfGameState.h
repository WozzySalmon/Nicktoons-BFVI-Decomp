#ifndef GAME_AENDOFGAMESTATE_H
#define GAME_AENDOFGAMESTATE_H

#include "game/ABaseMenuState.h"

// The text at the end of the game. Code in game/AEndOfGameState.cpp.
class AEndOfGameState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AEndOfGameState();
    virtual ~AEndOfGameState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    AInputHelper m_oButtons; // 0x15CC
};

#endif
