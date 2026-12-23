#ifndef GAME_TUNK7F06LISTITEM_H
#define GAME_TUNK7F06LISTITEM_H

#include "toshi/Defines.h"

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

#endif
