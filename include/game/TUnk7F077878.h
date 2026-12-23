#ifndef GAME_TUNK7F077878_H
#define GAME_TUNK7F077878_H

#include "game/TUnk7F18BD34.h"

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

// The player HUD (kept in lbl_8013524C; 0x3808 bytes). Its functions are in several
// files.
class TUnk7F077878 : public TUnk7F18BD34 {
public:
    TUnk7F077878() __asm__("fn_7F077878");
    virtual ~TUnk7F077878();

    void Unk7F077C18() __asm__("fn_7F077C18");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F077E70");
    void Unk7F0782AC();
    void Unk7F0797AC();
    const char *Unk7F0782B0();
    const char *Unk7F0782C0();
    const char *Unk7F079A78();
    const char *Unk7F079A88();
    // The name of a trophy's picture.
    const TCHAR *Unk7F077B9C(TINT a_iTrophy, TINT a_iUnk) __asm__("fn_7F077B9C");
    TFLOAT Unk7F077C0C() __asm__("fn_7F077C0C");
    TINT Unk7F0781AC(TINT a_iArg);
    TINT Unk7F0781C0(TINT a_iArg);
    TINT Unk7F077E4C(TUnk7F10E2B8Result *a_pResult);

    TUINT8 m_aUnk54[0x8];
    TUnk7F077C0CData *m_pUnk5C; // 0x5C
    TUINT8 m_aUnk60[0x37A8];
};

extern TUnk7F077878 *lbl_8013524C __asm__("lbl_8013524C");

#endif
