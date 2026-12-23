#ifndef GAME_ACHEATSENTRYMENUSTATE_H
#define GAME_ACHEATSENTRYMENUSTATE_H

#include "game/ABaseMenuState.h"

// The menu where the cheats' codes are put in (0xB274 bytes). Its code, in
// game/Unk7F05B768.cpp, is not written yet.
class ACheatsEntryMenuState : public ABaseMenuState {
public:
    ACheatsEntryMenuState() __asm__("fn_7F064410");

    TUINT8 m_aUnk15CC[0x9ca8];
};

#endif
