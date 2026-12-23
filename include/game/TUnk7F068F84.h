#ifndef GAME_TUNK7F068F84_H
#define GAME_TUNK7F068F84_H

#include "game/TUnk7F071B74.h"

// The sign of the pads' button for an action (0x208 bytes). Code in
// game/Unk7F068F84.cpp.
class TUnk7F068F84 : public TUnk7F18BD34 {
public:
    enum {
        ACTION_None = 0x30,
        MODE_Current = 11 // the control mode of now
    };

    TUnk7F068F84(TINT a_iAction, TFLOAT a_fScale);
    virtual ~TUnk7F068F84();

    void Init(TINT a_iAction, TFLOAT a_fScale, TINT a_iMode);

    TUnk7F071B74 m_oText;   // 0x54
    TWCHAR m_awText[0x20]; // 0x1C8
};

#endif
