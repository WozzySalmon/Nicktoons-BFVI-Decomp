#ifndef GAME_AGUIDOUBLETEXT_H
#define GAME_AGUIDOUBLETEXT_H

#include "game/AGUIText.h"

// A value of a menu's entry that has two texts, one above the other (0x33C
// bytes). Code in game/AGUIDoubleText.cpp.
class AGUIDoubleText : public T2GUIElement {
public:
    AGUIDoubleText();
    virtual ~AGUIDoubleText();
    virtual void SetColour(TUINT32 a_uiColour);

    void Init();
    void SetTexts(const TWCHAR *a_wszText1, const TWCHAR *a_wszText2);
    void UpdateSize();

    AGUIText m_oText1; // 0x54
    AGUIText m_oText2; // 0x1C8
};

#endif
