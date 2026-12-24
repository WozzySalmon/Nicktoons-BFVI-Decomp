#ifndef GAME_AENDOFGAMESTATE_H
#define GAME_AENDOFGAMESTATE_H

#include "game/ABaseMenuState.h"

// The text at the end of the game. Code in game/Unk7F04C94C.cpp.
class AEndOfGameState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AEndOfGameState();
    virtual ~AEndOfGameState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    AInputHelper m_oUnk15CC; // 0x15CC
};

#endif
