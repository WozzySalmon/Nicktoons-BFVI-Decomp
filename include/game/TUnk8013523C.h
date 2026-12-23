#ifndef GAME_TUNK8013523C_H
#define GAME_TUNK8013523C_H

#include "toshi/Defines.h"

// The object at lbl_8013523C: the button prompts' layout.
struct TUnk8013523C {
    virtual ~TUnk8013523C();

    struct TUnk8 {
        TUINT8 m_aUnk00[0x8];
        TFLOAT m_fUnk08; // 0x8: how far they are from the bottom of the screen
    };

    TUINT8 m_aUnk00[0x8];
    TUnk8 *m_pUnk08; // 0x8
};

extern TUnk8013523C *lbl_8013523C __asm__("lbl_8013523C");

#endif
