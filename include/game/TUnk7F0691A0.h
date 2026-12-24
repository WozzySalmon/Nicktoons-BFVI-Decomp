#ifndef GAME_TUNK7F0691A0_H
#define GAME_TUNK7F0691A0_H

#include "game/TUnk7F071B74.h"

// A button prompt: the sign of the button and what it does (0x3BC bytes).
// Code in game/Unk7F0691A0.cpp.
class TUnk7F0691A0 : public T2GUIElement {
public:
    TUnk7F0691A0();
    TUnk7F0691A0(TINT a_iMode, TINT a_iAction, const TWCHAR *a_wszText);
    virtual ~TUnk7F0691A0();

    void Init(TINT a_iMode, TINT a_iAction, const TWCHAR *a_wszText);
    void UpdateSize();

    TUnk7F071B74 m_oButton;   // 0x54
    TUnk7F071B74 m_oText;     // 0x1C8
    TWCHAR m_awButton[0x20]; // 0x33C
    TWCHAR m_awText[0x20];   // 0x37C
};

#endif
