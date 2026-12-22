#ifndef GAME_TUNK7F05023C_H
#define GAME_TUNK7F05023C_H

#include "toshi/Defines.h"

class TUnk7F072E50;

class TUnk7F05023C {
public:
    void Unk7F050E54() __asm__("fn_7F050E54");
    void Unk7F050EAC() __asm__("fn_7F050EAC");
    void Unk7F050F04() __asm__("fn_7F050F04");
    void Unk7F051010(TINT a_iUnk) __asm__("fn_7F051010");
    TINT m_iUnk0;             // 0x00
    TINT m_iUnk4;             // 0x04
    TINT m_iUnk8;             // 0x08
    TUINT8 m_aUnkC[0x84];     // 0x0c
    TINT m_iUnk90;            // 0x90
    TUnk7F072E50 *m_pUnk94;   // 0x94
    TINT m_iUnk98;            // 0x98

    void Unk7F050228();
    void Unk7F050D14(TINT a_iUnk4, TINT a_iUnk8);
    void Unk7F050D20(TINT a_iUnk4);
    void Unk7F050D28();
    void Unk7F050D40();
    void Unk7F050D58();
    void Unk7F050D6C();
    void Unk7F05100C();
    void Unk7F051124();
};

#endif
