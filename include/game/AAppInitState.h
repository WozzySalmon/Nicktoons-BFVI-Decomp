#ifndef GAME_AAPPINITSTATE_H
#define GAME_AAPPINITSTATE_H

#include "game/AGameState.h"

// The first state of the game (0x2C bytes): it makes most of the managers.
// Code in game/AAppInitState.cpp.
class AAppInitState : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~AAppInitState();

    AAppInitState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};


#endif
