#ifndef GAME_TUNK7F081F48_H
#define GAME_TUNK7F081F48_H

#include "toshi/Defines.h"

class TUnk7F081F48 {
public:
    TUnk7F081F48() __asm__("fn_7F081F48");
    void Init(void *a_pUnk, void *a_pUnk2) __asm__("fn_7F081F8C");

    TUINT8 m_aUnk00[0x08];
    void *m_pUnk08;
    void *m_pUnk0C;
    TUINT8 m_aUnk10[0x40];
};

#endif
