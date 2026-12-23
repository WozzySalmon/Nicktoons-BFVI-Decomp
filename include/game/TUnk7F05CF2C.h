#ifndef GAME_TUNK7F05CF2C_H
#define GAME_TUNK7F05CF2C_H

#include "game/TUnk7F18BD34.h"

// Parts of the bonus levels' result screens. Code in game/Unk7F05B768.cpp.

class TUnk7F05CF7C {
public:
    TUnk7F05CF7C() __asm__("fn_7F05CF7C");
    void Unk7F071F94(TINT a_iArg) __asm__("SetStyle__12TUnk7F071B74PC17TUnk7F071B74Style");
    void Unk7F071FB8() __asm__("ResetColour__12TUnk7F071B74");

    TUINT8 m_aUnk[0x188];
};

// A time (0x364 bytes): its text twice, the second one behind the first?
class TUnk7F05CFEC : public TUnk7F18BD34 {
public:
    TUnk7F05CFEC() __asm__("fn_7F05CFEC");
    virtual ~TUnk7F05CFEC();

    void fn_7F05D2B0(TINT a_iArg) __asm__("fn_7F05D2B0");
    void fn_7F05D1E8(TINT *a_p1, TINT *a_p2, TINT *a_p3, TFLOAT a_fValue) __asm__("fn_7F05D1E8");
    // Shows a time in seconds.
    void fn_7F05D0C4(TFLOAT a_fValue) __asm__("fn_7F05D0C4");

    TUnk7F05CF7C m_aUnk54[2]; // 0x54
};

// Which of the three rounds a player has won (0x5B8 bytes).
class TUnk7F05CF2C : public TUnk7F18BD34 {
public:
    TUnk7F05CF2C() __asm__("fn_7F05CC00");
    virtual ~TUnk7F05CF2C();

    void Unk7F05CD14(TBOOL a_bWon1, TBOOL a_bWon2, TBOOL a_bWon3) __asm__("fn_7F05CD14");
    void fn_7F05CF2C() __asm__("fn_7F05CF2C");

    TUINT8 m_aUnk54[3][0x1CC]; // 0x54
};

#endif
