#ifndef GAME_GAMEWORLD_H
#define GAME_GAMEWORLD_H

// The parts of the game's world that the states update each frame.

#include "game/AProjectileManager.h"
#include "game/ALight.h"
#include "game/TUnk7F0C54F4.h"
#include "game/TUnk7F13B6EC.h"
#include "game/TUnk80135560.h"
#include "game/TUnk8013558C.h"

class TUnk7F090230 {
public:
    void Unk7F090230(TFLOAT a_fDelta) __asm__("fn_7F090230");
};

extern TUnk7F090230 *lbl_8013530C __asm__("lbl_8013530C");
extern TUnk7F13B6EC *lbl_801355B0 __asm__("lbl_801355B0");
extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

#endif
