#ifndef GAME_TUNK7F090230_H
#define GAME_TUNK7F090230_H

#include "toshi/Defines.h"

// Updates the level's effects (1 byte). Code in game/Unk7F08EB40.cpp.
class TUnk7F090230 {
public:
    TUnk7F090230() __asm__("fn_7F090168");
    ~TUnk7F090230();

    void Unk7F090230(TFLOAT a_fDelta) __asm__("fn_7F090230");
    void Unk7F090254() __asm__("fn_7F090254");
};

extern TUnk7F090230 *lbl_8013530C __asm__("lbl_8013530C");

#endif
