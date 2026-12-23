#ifndef GAME_TUNK7F0933C8_H
#define GAME_TUNK7F0933C8_H

#include "toshi/TMatrix44.h"

// A particle effect an entity owns (0xD0 bytes), looked up by name.
class TUnk7F0933C8 {
public:
    TUnk7F0933C8() __asm__("fn_7F0933C8");
    ~TUnk7F0933C8();

    TBOOL Unk7F09350C(const TCHAR *a_szName) __asm__("fn_7F09350C");
    void Unk7F093670(const TMatrix44 &a_rcMatrix) __asm__("fn_7F093670");
    void Unk7F0938E0(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0938E0");
    void Unk7F0939D0() __asm__("fn_7F0939D0");
    void Unk7F093A6C() __asm__("fn_7F093A6C");
    void Unk7F093CCC(TFLOAT a_fDeltaTime) __asm__("fn_7F093CCC");

    TBOOL IsActive() const { return m_uiFlags & 1; }
    TBOOL IsFinished() const { return (m_uiFlags & 1) ^ 1; }

    TUINT32 m_uiFlags; // 0x0
    TUINT8 m_aUnk04[0xCC];
};

#endif
