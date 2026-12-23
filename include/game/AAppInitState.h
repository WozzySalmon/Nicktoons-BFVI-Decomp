#ifndef GAME_AAPPINITSTATE_H
#define GAME_AAPPINITSTATE_H

#include "game/AGameState.h"

// The first state of the game (0x2C bytes): it makes most of the managers.
// Code in game/Unk7F03C388.cpp.
class AAppInitState : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~AAppInitState();

    AAppInitState() __asm__("fn_7F03C3F8");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F03C508");
    virtual void OnInsertion() __asm__("fn_7F03C4C0");
    virtual void OnRemoval() __asm__("fn_7F03C908");

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};


#endif
