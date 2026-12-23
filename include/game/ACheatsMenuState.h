#ifndef GAME_ACHEATSMENUSTATE_H
#define GAME_ACHEATSMENUSTATE_H

#include "game/ABaseMenuState.h"

class ACheatsMenuState : public ABaseMenuState {
public:
    ACheatsMenuState() __asm__("fn_7F064888");

    TUINT8 m_aUnk15CC[0x18];
};

#endif
