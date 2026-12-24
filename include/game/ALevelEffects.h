#ifndef GAME_ALEVELEFFECTS_H
#define GAME_ALEVELEFFECTS_H

#include "toshi/Defines.h"

// Updates the level's effects (1 byte). Code in game/ATerrainLODBlock.cpp.
class ALevelEffects {
public:
    ALevelEffects() ;
    ~ALevelEffects();

    void Update(TFLOAT a_fDelta);
    void DestroyEffects();
};

extern ALevelEffects *lbl_8013530C __asm__("lbl_8013530C");

#endif
