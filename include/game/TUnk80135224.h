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
    TUINT8 m_aUnk4C[0x10C - 0x4C];
    TUINT8 m_aUnk10C[0x374 - 0x10C];
    TUINT8 m_aUnk374[0x3EC - 0x374];
    TUINT8 m_aUnk3EC[0x580 - 0x3EC];
    TUINT8 m_aUnk580[4];
};

struct TUnk80135224 {
    // The element the screens are added to.
    TUnk7F18BD34 *Unk7F0676B4() __asm__("Unk7F0676B4__12TUnk7F067140");

    TUINT8 m_aUnk[0x58];
    TUnk80135224Data *m_pUnk58;
};

#endif
