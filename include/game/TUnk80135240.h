#ifndef GAME_TUNK80135240_H
#define GAME_TUNK80135240_H

#include "toshi/Defines.h"

// The game's display (health, pickups, ...), kept in lbl_80135240; not a real
// layout yet. Code in game/Unk7F065C84.cpp.
class TUnk80135240 {
public:
    // Draws its models.
    void Unk7F0730CC(TFLOAT a_fUnk) __asm__("fn_7F0730CC");

    TUINT8 m_aUnk00[0x18];
    TBOOL m_bUnk18; // 0x18: behind the world
    TFLOAT m_fAlpha; // 0x1C
    TBOOL m_bUnk20; // 0x20: shown
};

extern TUnk80135240 *lbl_80135240 __asm__("lbl_80135240");

#endif
