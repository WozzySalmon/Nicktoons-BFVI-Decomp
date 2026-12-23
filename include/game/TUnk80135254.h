#ifndef GAME_TUNK80135254_H
#define GAME_TUNK80135254_H

#include "toshi/Defines.h"

// Something of the player HUD (0x44 bytes). Code in game/Unk7F07B17C.cpp.
class TUnk80135254 {
public:
    TUnk80135254() __asm__("fn_7F07B17C");
    ~TUnk80135254();

    TUINT8 m_aUnk00[0x44];
};

extern TUnk80135254 *lbl_80135254 __asm__("lbl_80135254");

#endif
