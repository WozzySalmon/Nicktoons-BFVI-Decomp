#ifndef GAME_TUNK8013558C_H
#define GAME_TUNK8013558C_H

#include "toshi/Defines.h"
#include "game/TUnk80135098.h"

// What the game keeps of each player.
struct TUnk7F10E2B8Player {
    TUINT8 m_aUnk00[0x8];
    TUnk80135098::TUnk138 m_oController; // 0x8
};

// The object at lbl_8013558C: the players.
class TUnk8013558C {
public:
    void Unk7F10E048() __asm__("fn_7F10E048");
    TUnk7F10E2B8Player *Unk7F10E2B8(TINT a_iPlayer) __asm__("fn_7F10E2B8");
    // The index of the player with this entity.
    TINT Unk7F10EB48(void *a_pEntity) __asm__("fn_7F10EB48");
};

#endif
