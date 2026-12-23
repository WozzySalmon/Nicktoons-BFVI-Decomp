#ifndef GAME_TUNK8013559C_H
#define GAME_TUNK8013559C_H

#include "toshi/Defines.h"

// What the interactable props share (4 bytes). Code in game/Unk7F123C34.cpp.
class TUnk8013559C {
public:
    TUnk8013559C() __asm__("fn_7F123C34");
    ~TUnk8013559C();

    // Each frame.
    void Unk7F123E20() __asm__("fn_7F123E20");

    TUINT8 m_aUnk00[4];
};

extern TUnk8013559C *lbl_8013559C __asm__("lbl_8013559C");

#endif
