#ifndef GAME_TUNK801350BC_H
#define GAME_TUNK801350BC_H

#include "toshi/Defines.h"

class TUnk7F0129BC;

class TUnk801350BC {
public:
    void Unk7F011FA0(TINT a_iId, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F011FA0");
    void Unk7F0121C8(TINT a_iArg1, TINT a_iArg2, TFLOAT a_fArg3) __asm__("fn_7F0121C8");
    TBOOL Unk7F011D2C(TUnk7F0129BC *a_pObj) __asm__("fn_7F011D2C");
    void Unk7F011EB8() __asm__("fn_7F011EB8");
    TBOOL Unk7F01246C() __asm__("fn_7F01246C");
    void Unk7F0124D8() __asm__("fn_7F0124D8");
    void Unk7F01259C(TFLOAT a_fUnk) __asm__("fn_7F01259C");
    TBOOL Unk7F0125FC() __asm__("fn_7F0125FC");
    void Unk7F012614(TINT a_iUnk) __asm__("fn_7F012614");
    void Unk7F01276C(TFLOAT a_fValue) __asm__("fn_7F01276C");
    TBOOL Unk7F0127EC(TINT a_iUnk) __asm__("fn_7F0127EC");
    void Unk7F0128C0() __asm__("fn_7F0128C0");
    TBOOL Unk7F012960(TINT a_iUnk) __asm__("fn_7F012960");

    TINT m_iUnk00; // 0x0
    TINT m_iUnk04; // 0x4
    TINT m_iUnk08; // 0x8
};

#endif
