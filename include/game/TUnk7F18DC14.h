#ifndef GAME_TUNK7F18DC14_H
#define GAME_TUNK7F18DC14_H

#include "game/TUnk7F18BD34.h"

// A GUI element of 0x78 bytes.
class TUnk7F18DC14 : public TUnk7F18BD34 {
public:
    TUnk7F18DC14() __asm__("fn_7F18DC14");
    virtual ~TUnk7F18DC14();

    void Unk7F18DC94(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F18DC94");

    TUINT8 m_aUnk54[0x24];
};

#endif
