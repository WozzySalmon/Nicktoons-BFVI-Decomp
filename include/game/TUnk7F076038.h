#ifndef GAME_TUNK7F076038_H
#define GAME_TUNK7F076038_H

#include "game/TUnk7F0703CC.h"
#include "toshi/T2Array.h"

// A bar that shows a value, as an enemy's health (0x314 bytes). Code in
// game/Unk7F076038.cpp.
class TUnk7F076038 : public T2GUIElement {
public:
    enum {
        BAR_Back,
        BAR_Value,
        NUM_BARS
    };

    TUnk7F076038();
    virtual ~TUnk7F076038();

    void Init();
    void SetValue(TINT a_iValue);

    T2Array<TUnk7F0701C0, NUM_BARS> m_aBars; // 0x54
    TINT m_iMax;                    // 0x30C
    TINT m_iValue;                  // 0x310
};

#endif
