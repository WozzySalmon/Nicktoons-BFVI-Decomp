#ifndef GAME_TUNK7F06LISTITEM_H
#define GAME_TUNK7F06LISTITEM_H

#include "game/TUnk7F18BD34.h"

// Picks one of a list entry's values.
class TUnk7F06Slider {
public:
    void Unk7F06B25C(TINT a_iValue) __asm__("fn_7F06B25C");

    TUINT8 m_aUnk[0x64];
};

// An entry of a menu's list of texts with values to choose from (made by
// TUnk7F06B4D4::Unk7F06BB7C). Not all of it is known.
class TUnk7F06ListItem {
public:
    // The number of the value chosen.
    TINT GetCurrent() const { return m_pItems[m_iIndex]; }
    // Adds a value.
    void Unk7F06E0F8(const void *a_pText1, const void *a_pText2, TBOOL a_bFlag) __asm__("fn_7F06E0F8");
    void Unk7F06E0A4(const void *a_pText, TBOOL a_bFlag) __asm__("fn_7F06E0A4");

    TUINT8 m_aUnk00[0x4bc];
    TUnk7F06Slider m_oUnk4BC; // 0x4BC
    TINT *m_pItems;           // 0x520
    TUINT8 m_aUnk524[0x870 - 0x524];
    TINT m_iIndex;            // 0x870
    TINT m_iUnk874;           // 0x874
};

// A menu's list of texts that scrolls, one of which can be chosen (0x9F0
// bytes; made by TUnk7F06B4D4::fn_7F06BC10).
class TUnk7F06E174 : public TUnk7F18BD34 {
public:
    virtual void Unk7F06E920() __asm__("fn_7F06E920");
    virtual void Unk7F06F228() __asm__("fn_7F06F228");
    virtual void Unk7F06F264() __asm__("fn_7F06F264");
    virtual void Unk7F06F1E8() __asm__("fn_7F06F1E8");
    virtual void Unk7F06EA30() __asm__("fn_7F06EA30");
    virtual void Unk7F0748A4() __asm__("Unk7F0748A4__12TUnk7F0741EC");
    virtual void Unk7F0748A8() __asm__("Unk7F0748A8__12TUnk7F0741EC");
    virtual void Unk7F06E5F4() __asm__("fn_7F06E5F4");
    virtual void Unk7F06F370() __asm__("Unk7F06F370__12TUnk7F06F088");
    virtual void Unk7F06F30C() __asm__("fn_7F06F30C");
    virtual void Unk7F06F2C4() __asm__("fn_7F06F2C4");

    // Adds a text.
    void Unk7F06F2A0(void *a_pText, TBOOL a_bUnk) __asm__("Unk7F06F2A0__12TUnk7F06F088Pvi");
    // The number of the text chosen.
    TINT GetCurrent() const { return m_piItems[m_iIndex]; }

    TUINT8 m_aUnk54[0x4bc - 0x54];
    TUnk7F06Slider m_oUnk4BC; // 0x4BC
    TINT *m_piItems;          // 0x520
    TUINT8 m_aUnk524[0x870 - 0x524];
    TINT m_iIndex;            // 0x870
    TUINT8 m_aUnk874[0x9f0 - 0x874];
};

// A value from 0 to 1 and the bar that shows it.
class TUnk7F071A88 {
public:
    void SetValue(TFLOAT a_fValue) __asm__("fn_7F071AF8");
    TFLOAT GetValue() const { return m_fValue; }
    void SetSound(TBOOL a_bSound) { m_bSound = a_bSound; }

    TUINT8 m_aUnk[0x610];
    TFLOAT m_fValue; // 0x610
    TBOOL m_bSound;  // 0x614: made-up name
};

// An entry of a menu's list of texts with such a value (made by
// TUnk7F06B4D4::Unk7F06BAE8).
class TUnk7F06SliderItem {
public:
    void SetSound(TBOOL a_bSound) { m_oUnk4C0.SetSound(a_bSound); }

    TUINT8 m_aUnk[0x4c0];
    TUnk7F071A88 m_oUnk4C0; // 0x4C0
};

#endif
