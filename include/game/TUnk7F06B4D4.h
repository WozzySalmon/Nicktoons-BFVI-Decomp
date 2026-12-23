#ifndef GAME_TUNK7F06B4D4_H
#define GAME_TUNK7F06B4D4_H

#include "toshi/Defines.h"

class TUnk7F06ListItem;
class TUnk7F18BD34;
class TUnk7F0683D0;

// A menu screen's list of texts (0x264 bytes; ABaseMenuState holds one).
class TUnk7F06E174;

class TUnk7F06B4D4 {
public:
    void Unk7F06B7C4() __asm__("fn_7F06B7C4");
    void Unk7F06B808() __asm__("fn_7F06B808");
    TUnk7F0683D0 *Unk7F06B9DC(const void *a_pText, void *a_pArg1, void *a_pArg2) __asm__("fn_7F06B9DC");
    void Unk7F06BA6C(const void *a_pText, void *a_pArg) __asm__("fn_7F06BA6C");
    TUnk7F06ListItem *Unk7F06BB7C(const void *a_pText, TBOOL a_bFlag, void *a_pArg1, void *a_pArg2) __asm__("fn_7F06BB7C");
    TUnk7F0683D0 *Unk7F06BCA4(TINT a_iNumber, void *a_pSlot, const void *a_pText, TBOOL a_bFlag) __asm__("fn_7F06BCA4");
    void Unk7F06BD38(TINT a_iArg) __asm__("fn_7F06BD38");
    void Unk7F06BF5C(TBOOL a_bUnk) __asm__("fn_7F06BF5C");
    void Unk7F06C248() __asm__("fn_7F06C248");
    void Unk7F06C534() __asm__("Unk7F06C534__12TUnk7F06B4D4");
    void Unk7F06C580(void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06C580");
    void Unk7F06C664(TINT a_iValue) __asm__("fn_7F06C664");
    void Unk7F06C818() __asm__("fn_7F06C818");
    void Unk7F06CA24() __asm__("fn_7F06CA24");
    TBOOL Unk7F06CBE0() __asm__("fn_7F06CBE0");
    TBOOL Unk7F06CC2C() __asm__("fn_7F06CC2C");
    TUnk7F06E174 *fn_7F06BC10(TINT a_iArg1, TINT a_iArg2, void *a_pArg3, void *a_pArg4) __asm__("fn_7F06BC10");
    void Unk7F06BF38(TINT a_iArg);
    void Unk7F06C0E4(TINT a_iArg) __asm__("fn_7F06C0E4");
    // Its size, and setting it.
    void Unk7F18C4A8(TFLOAT *a_pfWidth, TFLOAT *a_pfHeight) __asm__("fn_7F18C4A8");
    void Unk7F0745FC(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("Unk7F0745FC__12TUnk7F0741ECff");
    void Hide() { m_uiFlags &= ~1u; }
    void Show() { m_uiFlags |= 1; }
    TINT GetUnk140() const { return m_iUnk140; }

    TUINT8 m_aUnk00[0x48];
    TUINT32 m_uiFlags; // 0x48
    TUINT8 m_aUnk4C[0xB0 - 0x4C];
    TUnk7F18BD34 *m_pUnkB0; // 0xB0
    TUINT8 m_aUnkB4[0x140 - 0xB4];
    TINT m_iUnk140;    // 0x140
    TUINT8 m_aUnk144[0x25C - 0x144];
    TINT m_iUnk25C;    // 0x25C
    TUINT8 m_aUnk260[0x4];
};

#endif
