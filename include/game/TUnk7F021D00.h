#ifndef GAME_TUNK7F021D00_H
#define GAME_TUNK7F021D00_H

#include "toshi/Defines.h"

// The cheats (the object at lbl_801350EC): whether each is found and whether
// it is on.
class TUnk7F021D00 {
public:
    ~TUnk7F021D00();

    // Turns the cheats on or off.
    void Unk7F021788(TBOOL a_bOn, TBOOL a_bUnk) __asm__("fn_7F021788");
    void Update() __asm__("fn_7F0217D8");
    void Unk7F021CD0(TINT a_iValue) __asm__("fn_7F021CD0");
    void Unk7F021D0C(TINT a_iIndex, TINT a_iValue) __asm__("fn_7F021D0C");
    void Unk7F021D1C(TINT a_iIndex, TINT a_iValue) __asm__("fn_7F021D1C");
    TINT Unk7F021D80(TINT a_iIndex) __asm__("fn_7F021D80");
    // The number of its name's text.
    TINT Unk7F021D90(TINT a_iIndex) __asm__("fn_7F021D90");
    TINT Unk7F021DA0(TINT a_iIndex) __asm__("fn_7F021DA0");
    TINT Unk7F021DB0(TINT a_iIndex) __asm__("fn_7F021DB0");
};

extern TUnk7F021D00 *lbl_801350EC __asm__("lbl_801350EC");

#endif
