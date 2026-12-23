#ifndef GAME_TUNK80135224_H
#define GAME_TUNK80135224_H

#include "toshi/Defines.h"

class TUnk7F18BD34;

// The text styles the menu screens pass with each text (at +0x58 of the
// object at lbl_80135224). What each style is for is only known from use:
// 0x34 and 0x4C go with titles, 0x374 and 0x10C with the entries.
struct TUnk80135224Data {
    TUINT8 m_aUnk00[0x4];
    TUINT8 m_aUnk04[0x34 - 0x4];
    TUINT8 m_aUnk34[0x4C - 0x34];
    TUINT8 m_aUnk4C[0xAC - 0x4C];
    TUINT8 m_aUnkAC[0x10C - 0xAC];
    TUINT8 m_aUnk10C[0x148 - 0x10C];
    TUINT8 m_aUnk148[0x1E4 - 0x148]; // 0x148: a button's text
    TUINT8 m_aUnk1E4[0x244 - 0x1E4];
    TUINT8 m_aUnk244[0x2A4 - 0x244];
    TUINT8 m_aUnk2A4[0x33C - 0x2A4];
    TUINT8 m_aUnk33C[0x374 - 0x33C];
    TUINT8 m_aUnk374[0x3EC - 0x374];
    TUINT8 m_aUnk3EC[0x56C - 0x3EC]; // 0x3EC: a button's frame
    TUINT8 m_aUnk56C[0x580 - 0x56C];
    TUINT8 m_aUnk580[0x590 - 0x580];
    TUINT8 m_aUnk590[0x5B0 - 0x590];
    struct TUnk5B0 {
        TUINT8 m_aUnk00[0x4];
        TFLOAT m_fUnk04;
        TUINT8 m_aUnk08[0x4];
        TFLOAT m_fUnk0C;
    } m_oUnk5B0;               // 0x5B0
    TUINT8 m_aUnk5C0[0x894 - 0x5C0];
    TFLOAT m_fUnk894;          // 0x894
    TUINT8 m_aUnk898[0x8E4 - 0x898];
    TFLOAT m_fUnk8E4;          // 0x8E4
    TUINT8 m_aUnk8E8[0x970 - 0x8E8];
    TFLOAT m_fUnk970;          // 0x970: the bonus timer's text scale
    TUINT8 m_aUnk974[0x9C4 - 0x974];
    TFLOAT m_fUnk9C4;          // 0x9C4: the autosave text's distance from the right,
    TFLOAT m_fUnk9C8;          // 0x9C8: from the bottom,
    TFLOAT m_fUnk9CC;          // 0x9CC: and from the bottom over the HUD
    TUINT8 m_aUnk9D0[0xA08 - 0x9D0];
    TFLOAT m_fUnkA08;          // 0xA08
    TFLOAT m_fUnkA0C;          // 0xA0C
};

struct TUnk80135224 {
    // The element the screens are added to.
    TUnk7F18BD34 *Unk7F0676B4() __asm__("Unk7F0676B4__12TUnk7F067140");

    TUINT8 m_aUnk[0x58];
    TUnk80135224Data *m_pUnk58;
};

#endif
