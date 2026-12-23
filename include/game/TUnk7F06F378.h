#ifndef GAME_TUNK7F06F378_H
#define GAME_TUNK7F06F378_H

#include "game/TUnk7F0676F4.h"

class TUnk7F18BD34;

// Style/animation state object with a float progress value.
class TUnk7F0677D4 : public TUnk7F0676F4 {
public:
    TFLOAT Unk7F067C9C();
    void Unk7F067B28() __asm__("Reset__12TUnk7F0677D4");
    void Unk7F067AE4(TINT a_iArg1, TINT a_iArg2) __asm__("SetPlaying__12TUnk7F0677D4ii");
    void Unk7F067CB0(TUnk7F0676F4 *a_pSrc) __asm__("SetSettings__12TUnk7F0677D4RC12TUnk7F0676F4");
    void Unk7F067878(TUnk7F0676F4 *a_pSrc) __asm__("Init__12TUnk7F0677D4RC12TUnk7F0676F4");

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

// The elements an animation works on (0x34 bytes); the vtable pointer is at
// 0x30.
class TUnk7F069FD0 {
public:
    TUnk7F069FD0(TINT a_iUnk) __asm__("fn_7F069FD0");
    virtual ~TUnk7F069FD0();

    // Forgets an element.
    void Unk7F06A154(TUnk7F18BD34 *a_pElement) __asm__("fn_7F06A154");

    TUINT8 m_aUnk00[0x2C];
    TBOOL m_bPlaying; // 0x2C
};

// An animation of GUI elements (0x78 bytes). Code in game/Unk7F065C84.cpp.
class TUnk7F06F378 : public TUnk7F069FD0 {
public:
    TUnk7F06F378() __asm__("fn_7F06F378");
    virtual ~TUnk7F06F378();

    // Adds an element.
    void Unk7F06F410(const TUnk7F0676F4 *a_pParams, TUnk7F18BD34 *a_pElement) __asm__("fn_7F06F410");
    void Unk7F06F464(TFLOAT a_fDeltaTime) __asm__("fn_7F06F464");
    void Unk7F06F528();
    void Unk7F06F54C(TBOOL a_bPlaying) __asm__("fn_7F06F54C");
    TBOOL IsPlaying() const { return m_bPlaying; }

    TUnk7F0677D4 m_oUnk34; // 0x34
};

#endif
