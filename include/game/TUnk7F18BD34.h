#ifndef GAME_TUNK7F18BD34_H
#define GAME_TUNK7F18BD34_H

#include "toshi/Defines.h"

class TUnk7F18BD34 {
public:
    TUnk7F18BD34() __asm__("fn_7F18BD34");
    void Unk7F18BE50(TUnk7F18BD34 *a_pNode) __asm__("fn_7F18BE50");
    void Unk7F18BD10() __asm__("fn_7F18BD10");
    void ClearUnk0C() { Unk7F18BD10(); m_iUnk0C = 0; }
    void Unk7F18BED0(TFLOAT a_fUnk) __asm__("fn_7F18BED0");

    TINT m_iUnk00;
    TUINT8 m_aUnk04[8];
    TINT m_iUnk0C;
    TUINT8 m_aUnk10[0x2c];
    TFLOAT m_fUnk3C;
    TUINT8 m_aUnk40[8];
    TUINT32 m_uiUnk48;
    TUINT8 m_aUnk4C[4];
    TINT m_iUnk50;
};

#endif
