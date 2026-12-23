#ifndef GAME_TUNK7F0726C4_H
#define GAME_TUNK7F0726C4_H

#include "game/TUnk7F071B74.h"

// A value of a menu's entry that has two texts, one above the other (0x33C
// bytes). Code in game/Unk7F0726C4.cpp.
class TUnk7F0726C4 : public TUnk7F18BD34 {
public:
    TUnk7F0726C4();
    virtual ~TUnk7F0726C4();
    virtual void SetColour(TUINT32 a_uiColour);

    void Init();
    void SetTexts(const TWCHAR *a_wszText1, const TWCHAR *a_wszText2);
    void UpdateSize();

    TUnk7F071B74 m_oText1; // 0x54
    TUnk7F071B74 m_oText2; // 0x1C8
};

#endif
