#ifndef GAME_ABUTTONSIGN_H
#define GAME_ABUTTONSIGN_H

#include "game/AGUIText.h"

// The sign of the pads' button for an action (0x208 bytes). Code in
// game/AButtonSign.cpp.
class AButtonSign : public T2GUIElement {
public:
    enum {
        ACTION_None = 0x30,
        MODE_Current = 11 // the control mode of now
    };

    AButtonSign(TINT a_iAction, TFLOAT a_fScale);
    virtual ~AButtonSign();

    void Init(TINT a_iAction, TFLOAT a_fScale, TINT a_iMode);

    AGUIText m_oText;   // 0x54
    TWCHAR m_awText[0x20]; // 0x1C8
};

#endif
