#ifndef GAME_TUNKSTATEMGR_H
#define GAME_TUNKSTATEMGR_H

#include "toshi/Defines.h"

class AGameState;

// The stack of game states.
class TUnkStateMgr {
public:
    void fn_7F0460C0(void *a_pState) __asm__("fn_7F0460C0");
    void Unk7F046234() __asm__("fn_7F046234");
    AGameState *Unk7F04640C() __asm__("fn_7F04640C");
    void Unk7F046518(TBOOL a_bUnk) __asm__("fn_7F046518");
    void Unk7F046638(TFLOAT a_fUnk) __asm__("fn_7F046638");
    void Unk7F04686C(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F04686C");
    void Unk7F0465E4(TFLOAT a_fValue) __asm__("fn_7F0465E4");
    TBOOL Unk7F046690() __asm__("fn_7F046690");
};

#endif
