#ifndef GAME_TUNK7F06B4D4_H
#define GAME_TUNK7F06B4D4_H

#include "game/TUnk7F18BD34.h"

class TUnk7F06ListItem;
class TUnk7F06SliderItem;
class TUnk7F0683D0;

// A menu screen's list of texts (0x264 bytes; ABaseMenuState holds one).
class TUnk7F06E174;

class TUnk7F06B4D4 : public TUnk7F18BD34 {
public:
    TUnk7F06B4D4() __asm__("fn_7F06B4D4");
    virtual ~TUnk7F06B4D4();
    virtual void Unk7F07461C(void *a_pArg) __asm__("SetStyle__12TUnk7F07347CPC17TUnk7F07347CStyle");
    virtual void Unk7F07488C() __asm__("Unk7F07488C__12TUnk7F07347C");
    virtual void Unk7F074890() __asm__("Unk7F074890__12TUnk7F07347C");
    virtual void Unk7F06BF5C(TBOOL a_bUnk) __asm__("fn_7F06BF5C");
    // Whether an answer has been chosen (GetUnk140 is which).
    virtual TBOOL Unk7F06CBE0() __asm__("fn_7F06CBE0");
    virtual void Unk7F06B808() __asm__("fn_7F06B808");
    virtual void Unk7F06C02C() __asm__("fn_7F06C02C");

    void Unk7F06B6B4() __asm__("fn_7F06B6B4");
    void Unk7F06C698(TINT a_iArg) __asm__("fn_7F06C698");
    void Unk7F06B7C4() __asm__("fn_7F06B7C4");
    TUnk7F0683D0 *Unk7F06B9DC(const void *a_pText, void *a_pArg1, void *a_pArg2) __asm__("fn_7F06B9DC");
    void Unk7F06BA6C(const void *a_pText, void *a_pArg) __asm__("fn_7F06BA6C");
    TUnk7F06ListItem *Unk7F06BB7C(const void *a_pText, TBOOL a_bFlag, void *a_pArg1, void *a_pArg2) __asm__("fn_7F06BB7C");
    TUnk7F0683D0 *Unk7F06BCA4(TINT a_iNumber, void *a_pSlot, const void *a_pText, TBOOL a_bFlag) __asm__("fn_7F06BCA4");
    TUnk7F06SliderItem *Unk7F06BAE8(const void *a_pText, void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06BAE8");
    void Unk7F06BD38(TINT a_iArg) __asm__("fn_7F06BD38");
    void Unk7F06C248() __asm__("fn_7F06C248");
    void Unk7F06C534() __asm__("Unk7F06C534__12TUnk7F06B4D4");
    void Unk7F06C580(void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06C580");
    void Unk7F06C664(TINT a_iValue) __asm__("fn_7F06C664");
    void Unk7F06C818() __asm__("fn_7F06C818");
    void Unk7F06CA24() __asm__("fn_7F06CA24");
    TBOOL Unk7F06CC2C() __asm__("fn_7F06CC2C");
    TUnk7F06E174 *fn_7F06BC10(TINT a_iArg1, TINT a_iArg2, void *a_pArg3, void *a_pArg4) __asm__("fn_7F06BC10");
    void Unk7F06BF38(TINT a_iArg);
    void Unk7F06C0E4(TINT a_iArg) __asm__("fn_7F06C0E4");
    void Unk7F0745FC(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("SetDimensions__12TUnk7F07347Cff");
    TINT GetUnk134() const { return m_iUnk134; }
    TINT GetUnk140() const { return m_iUnk140; }
    TINT GetUnk25C() const { return m_iUnk25C; }

    TUINT8 m_aUnk54[0xB0 - 0x54];
    TUnk7F18BD34 *m_pUnkB0; // 0xB0
    TUINT8 m_aUnkB4[0x134 - 0xB4];
    TINT m_iUnk134;    // 0x134: the entry that is marked
    TUINT8 m_aUnk138[0x140 - 0x138];
    TINT m_iUnk140;    // 0x140
    TUINT8 m_aUnk144[0x25C - 0x144];
    TINT m_iUnk25C;    // 0x25C
    TUINT8 m_aUnk260[0x4];
};

#endif
