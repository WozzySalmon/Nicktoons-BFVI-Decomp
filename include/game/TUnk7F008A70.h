#ifndef GAME_TUNK7F008A70_H
#define GAME_TUNK7F008A70_H

#include "toshi/Defines.h"
#include "game/TUnk80135098.h"

// What Unk7F009830 finds: the button and whose controller it is.
struct TUnk7F009830Result {
    TINT m_iUnk0;
    TUnk80135098::TUnk138 m_oController;
};

// 0x20 bytes: a count, a map and the vtable pointer at 0x1C.
class TUnk7F008A70 {
public:
    TUnk7F008A70() __asm__("fn_7F008A70");

    void Unk7F008B20() __asm__("Unk7F008B20__12TUnk7F008A70");
    void Unk7F008D94() __asm__("fn_7F008D94");
    void Unk7F008E50(TFLOAT a_fDeltaTime) __asm__("fn_7F008E50");
    void Unk7F00976C(TINT a_iKey, TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F00976C");
    TUnk7F009830Result Unk7F009830(TINT a_iUnk) __asm__("fn_7F009830");
    TINT Unk7F0097D0(TINT a_iArg) __asm__("fn_7F0097D0");

    TINT m_iUnk00;
    TUINT8 m_aUnk04[0x18];
    virtual ~TUnk7F008A70();
};

#endif
