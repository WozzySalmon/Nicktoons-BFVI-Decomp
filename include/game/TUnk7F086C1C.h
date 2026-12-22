#ifndef GAME_TUNK7F086C1C_H
#define GAME_TUNK7F086C1C_H

#include "toshi/Defines.h"

class TString8;

class TUnk7F086C1C {
public:
    void Unk7F08B2A8(const TString8 &a_rString) __asm__("fn_7F08B2A8");
    void Unk7F08B1D4(const TString8 &a_rString) __asm__("fn_7F08B1D4");
    TINT Unk7F0894AC(const TString8 &a_rString, TINT a_iValue) __asm__("fn_7F0894AC");
    void Unk7F089C1C(TINT a_iValue) __asm__("Unk7F089C1C__12TUnk7F086C1Ci");
    TINT Unk7F08B5B0(TINT a_iValue) __asm__("fn_7F08B5B0");
    TINT Unk7F08B6C0(TINT a_iValue) __asm__("Unk7F08B6C0__12TUnk7F086C1Ci");
    void Unk7F088808() __asm__("fn_7F088808");
    void Unk7F089424() __asm__("fn_7F089424");
    void Unk7F0897B8() __asm__("fn_7F0897B8");
    TBOOL fn_7F08A194(const TCHAR *a_pName) __asm__("fn_7F08A194");
    void Unk7F08AAC8() __asm__("fn_7F08AAC8");
    void Unk7F08BC3C(const TCHAR *a_szName, TINT a_iValue) __asm__("fn_7F08BC3C");
    void Unk7F08BF9C(TString8 &a_rString) __asm__("fn_7F08BF9C");
    void Unk7F08C1B0() __asm__("fn_7F08C1B0");
};

#endif
