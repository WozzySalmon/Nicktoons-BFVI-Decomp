#ifndef GAME_AHEALTHBAR_H
#define GAME_AHEALTHBAR_H

#include "game/AGUIPicture.h"
#include "toshi/T2Array.h"

// A bar that shows a value, as an enemy's health (0x314 bytes). Code in
// game/Unk7F076038.cpp.
class AHealthBar : public T2GUIElement {
public:
    enum {
        BAR_Back,
        BAR_Value,
        NUM_BARS
    };

    AHealthBar();
    virtual ~AHealthBar();

    void Init();
    void SetValue(TINT a_iValue);

    T2Array<AGUIPolygon, NUM_BARS> m_aBars; // 0x54
    TINT m_iMax;                    // 0x30C
    TINT m_iValue;                  // 0x310
};

#endif
