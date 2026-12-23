#ifndef GAME_AARTMENUSTATE_H
#define GAME_AARTMENUSTATE_H

#include "game/ABaseMenuState.h"

// The menu with the drawings (0x167C bytes). Its code, in
// game/Unk7F045B74.cpp, is not written yet.
class AArtMenuState : public ABaseMenuState {
public:
    AArtMenuState() __asm__("fn_7F046CF4");

    TUINT8 m_aUnk15CC[0xb0];
};

#endif
