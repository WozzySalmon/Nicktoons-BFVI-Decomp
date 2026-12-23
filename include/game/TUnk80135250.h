#ifndef GAME_TUNK80135250_H
#define GAME_TUNK80135250_H

#include "toshi/Defines.h"

// What an entity that can be aimed at has.
class TUnk7F07A63C {
public:
    TUINT8 m_aUnk00[0x8];
    void *m_pOwner; // 0x8
};

// Those things (0x18 bytes). Code in game/Unk7F07A4C8.cpp.
class TUnk80135250 {
public:
    TUnk80135250() __asm__("fn_7F07A4C8");
    ~TUnk80135250();

    TUnk7F07A63C *Unk7F07A63C(TINT a_iUnk) __asm__("fn_7F07A63C");
    void Unk7F07A6D0(TUnk7F07A63C *a_pUnk) __asm__("fn_7F07A6D0");

    TUINT8 m_aUnk00[0x18];
};

extern TUnk80135250 *lbl_80135250 __asm__("lbl_80135250");

#endif
