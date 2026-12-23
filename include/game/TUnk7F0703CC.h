#ifndef GAME_TUNK7F0703CC_H
#define GAME_TUNK7F0703CC_H

#include "game/TUnk7F0676F4.h"
#include "game/TUnk7F18BD34.h"

// Two GUI elements that can be animated, and their animations. Code in game/Unk7F065C84.cpp.

// Style/animation state object with a float progress value.
class TUnk7F0677D4 : public TUnk7F0676F4 {
public:
    TFLOAT Unk7F067C9C();
    void Unk7F067B28() __asm__("fn_7F067B28");
    void Unk7F067AE4(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F067AE4");
    void Unk7F067CB0(TUnk7F0676F4 *a_pSrc) __asm__("fn_7F067CB0");
    void Unk7F067878(TUnk7F0676F4 *a_pSrc) __asm__("fn_7F067878");

    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TINT m_iUnk38;
    TINT m_iUnk3C;
    TUINT8 m_aUnk40[4];
};

// GUI element class whose vtable is lbl_80052120.
class TUnk7F06F378 {
public:
    void Unk7F06F528();
    void Unk7F06F54C(void *a_pUnk) __asm__("fn_7F06F54C");
    void Unk7F06F410(void *a_pUnk, TINT a_iValue) __asm__("fn_7F06F410");

    TUINT8 m_aUnk00[0x2c];
    void *m_pUnk2C;
    TUINT8 m_aUnk30[4];
    TUnk7F0677D4 m_oUnk34;
};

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
    void Unk7F07021C(void *a_pUnk);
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
