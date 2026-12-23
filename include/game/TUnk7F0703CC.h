#ifndef GAME_TUNK7F0703CC_H
#define GAME_TUNK7F0703CC_H

#include "game/TUnk7F06F378.h"
#include "game/TUnk7F0676F4.h"
#include "game/TUnk7F18BD34.h"

// Two GUI elements that can be animated, and their animations. Code in game/Unk7F065C84.cpp.

class TUnk7F070970 {
public:
    void Unk7F070A08(void *a_pUnk, TINT a_iValue) __asm__("fn_7F070A08");
    void Unk7F070B2C(void *a_pUnk) __asm__("fn_7F070B2C");

    TUINT8 m_aUnk00[0x78];
};

// 0x16C bytes.
class TUnk7F0703CC : public TUnk7F18BD34 {
public:
    TUnk7F0703CC() __asm__("fn_7F0703CC");
    virtual ~TUnk7F0703CC();

    void Unk7F0704C4(TUINT32 a_uiFlag, TBOOL a_bSet);

    TUINT8 m_aUnk54[0x168 - 0x54];
    TUINT8 m_uiUnk168; // 0x168
    TUINT8 m_aUnk169[3];
};

// 0x15C bytes.
class TUnk7F0701C0 : public TUnk7F18BD34 {
public:
    TUnk7F0701C0() __asm__("fn_7F07016C");
    virtual ~TUnk7F0701C0();

    void Unk7F070358();
    void Unk7F07021C(TBOOL a_bPlaying);
    void Unk7F070240(void *a_pUnk);
    void Unk7F070334(void *a_pUnk, TINT a_iValue);
    void Unk7F070384();
    void Unk7F070264(TUINT32 a_uiFlag, TBOOL a_bSet);
    void Unk7F07035C(TBOOL a_bSet);

    TUINT8 m_aUnk54[0x68 - 0x54];
    TUnk7F06F378 m_oUnk68;  // 0x68
    TUnk7F070970 m_oUnkE0;  // 0xE0
    TUINT8 m_uiUnk158; // 0x158
    TUINT8 m_aUnk159[3];
};

#endif
