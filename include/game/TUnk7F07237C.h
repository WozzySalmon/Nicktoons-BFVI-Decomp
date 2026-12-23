#ifndef GAME_TUNK7F07237C_H
#define GAME_TUNK7F07237C_H

#include "game/TUnk7F06B4D4.h"

// The text item of a menu's list.
class TUnk7F071E48 : public TUnk7F18BD34 {
public:
    TUINT8 m_aUnk54[0x70 - 0x54];
    TINT m_iUnk70; // 0x70
};

// A menu with one text, for messages (0x268 bytes): the autosave text and the
// save and load messages. Code in game/Unk7F065C84.cpp.
class TUnk7F07237C : public TUnk7F06B4D4 {
public:
    TUnk7F07237C() __asm__("fn_7F07237C");
    virtual ~TUnk7F07237C();

    void Unk7F072418(const void *a_pText) __asm__("fn_7F072418");
    void Unk7F0724E8(void *a_pStyle) __asm__("fn_7F0724E8");

    void SetTextUnk70(TINT a_iUnk) TSTRIPPED;

    TUnk7F071E48 *m_pText; // 0x264
};

inline void TUnk7F07237C::SetTextUnk70(TINT a_iUnk)
{
    m_pText->m_iUnk70 = a_iUnk;
}

#endif
