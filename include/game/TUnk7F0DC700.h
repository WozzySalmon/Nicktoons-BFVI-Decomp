#ifndef GAME_TUNK7F0DC700_H
#define GAME_TUNK7F0DC700_H

#include "game/TUnkRootData.h"

// Bases of an enemy's movement and attack helpers (code in game/Unk7F0DC700.cpp).
class TUnk7F0DC700 : public TUnkRootData {
public:
    TUnk7F0DC700() __asm__("fn_7F0DC700");
    virtual ~TUnk7F0DC700();
    TFLOAT Unk7F0DC954() __asm__("fn_7F0DC954");
    TBOOL Unk7F0DC87C(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0DC87C");
    TBOOL Unk7F0DC8E8(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0DC8E8");
};

class TUnk7F0DCA70 : public TUnkRootData {
public:
    TUnk7F0DCA70() __asm__("fn_7F0DCA70");
    virtual ~TUnk7F0DCA70();
    void *Unk7F0DCE10(TINT a_i) __asm__("fn_7F0DCE10");
};

#endif
