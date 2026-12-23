#ifndef GAME_TUNK7F077878_H
#define GAME_TUNK7F077878_H

#include "toshi/Defines.h"

class TUnk7F077C0CData {
public:
    TUINT8 m_aUnk00[0x1C];
    void *m_apUnk1C[33];
    void *m_apUnkA0[6];
    TUINT8 m_aUnkB8[0x40];
    const char *m_pUnkF8;
    const char *m_pUnkFC;
    TUINT8 m_aUnk100[0x24];
    const char *m_pUnk124;
    const char *m_pUnk128;
    TUINT8 m_aUnk12C[0x10];
    TFLOAT m_fUnk13C;
};

class TUnk7F10E2B8Result;

// The player HUD's owner (kept in lbl_8013524C). Its functions are in several
// files.
class TUnk7F077878 {
public:
    void Unk7F07A8F4(TUINT32 a_uiVal) __asm__("fn_7F07A8F4");
    void Unk7F0782AC();
    void Unk7F0797AC();
    const char *Unk7F0782B0();
    const char *Unk7F0782C0();
    const char *Unk7F079A78();
    const char *Unk7F079A88();
    TFLOAT Unk7F077C0C() __asm__("fn_7F077C0C");
    TINT Unk7F0781AC(TINT a_iArg);
    TINT Unk7F0781C0(TINT a_iArg);
    TINT Unk7F077E4C(TUnk7F10E2B8Result *a_pResult);
    void Unk7F078E98();
    void Unk7F078F14(TINT a_iArg) __asm__("fn_7F078F14");
    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0x58];
    TUnk7F077C0CData *m_pUnk5C;
};

extern TUnk7F077878 *lbl_8013524C __asm__("lbl_8013524C");

#endif
