#ifndef GAME_AINGAMESTATE_H
#define GAME_AINGAMESTATE_H

#include "game/AGameState.h"

// A running level (0xB0 bytes); the layout is a placeholder. Code in
// game/Unk7F03F09C.cpp.
class AInGameState {
    TDECLARE_CLASS();

public:
    AInGameState() __asm__("fn_7F03F10C");

    TUINT8 m_aUnk[0xac];
};

#endif
