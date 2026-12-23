#ifndef GAME_TUNK7F0694B0_H
#define GAME_TUNK7F0694B0_H

#include "game/TUnk7F18BD34.h"

// The GUI element with the button prompts (0x130C bytes).
class TUnk7F0694B0 : public TUnk7F18BD34 {
public:
    TUnk7F0694B0() __asm__("fn_7F0694B0");
    virtual ~TUnk7F0694B0();
    virtual void Unk7F069764() __asm__("fn_7F069764");

    void Unk7F0695A4(TINT a_iPrompts) __asm__("fn_7F0695A4");

    TUINT8 m_aUnk54[0x130C - 0x54];
};

#endif
