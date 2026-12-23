#ifndef GAME_TUNK7F0683D0_H
#define GAME_TUNK7F0683D0_H

#include "game/TUnk7F18BD34.h"

// An entry of a menu's list of texts (0x364 bytes).
class TUnk7F0683D0 : public TUnk7F18BD34 {
public:
    TUnk7F0683D0() __asm__("fn_7F068314");
    virtual ~TUnk7F0683D0();
    virtual void UnkSlot19();
    virtual void UnkSlot20();
    virtual void UnkSlot21();
    virtual void SetEnabled(TBOOL a_bEnabled); // made-up name: FALSE for an empty save slot

    void Unk7F0685EC(void *a_pStyle) __asm__("fn_7F0685EC");
    void Unk7F068644(void *a_pStyle) __asm__("fn_7F068644");
    void Unk7F06867C(const void *a_pText) __asm__("fn_7F06867C");
    void Unk7F068848(TBOOL a_bUnk) __asm__("fn_7F068848");
    void Unk7F068A18() __asm__("fn_7F068A18");

    TUINT8 m_aUnk54[0x214 - 0x54];
    TINT m_iUnk214; // 0x214
    TUINT8 m_aUnk218[0x364 - 0x218];
};

#endif
