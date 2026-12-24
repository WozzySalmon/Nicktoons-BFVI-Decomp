#ifndef GAME_ABUTTONPROMPT_H
#define GAME_ABUTTONPROMPT_H

#include "game/AGUIText.h"

// A button prompt: the sign of the button and what it does (0x3BC bytes).
// Code in game/AButtonPrompt.cpp.
class AButtonPrompt : public T2GUIElement {
public:
    AButtonPrompt();
    AButtonPrompt(TINT a_iMode, TINT a_iAction, const TWCHAR *a_wszText);
    virtual ~AButtonPrompt();

    void Init(TINT a_iMode, TINT a_iAction, const TWCHAR *a_wszText);
    void UpdateSize();

    AGUIText m_oButton;   // 0x54
    AGUIText m_oText;     // 0x1C8
    TWCHAR m_awButton[0x20]; // 0x33C
    TWCHAR m_awText[0x20];   // 0x37C
};

#endif
