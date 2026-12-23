#ifndef GAME_TUNK7F06FFA8_H
#define GAME_TUNK7F06FFA8_H

#include "game/TUnk7F071B74.h"

// A GUI text element with more parts (0x37C bytes).
class TUnk7F06FFA8 : public TUnk7F071B74 {
public:
    TUnk7F06FFA8() __asm__("fn_7F06FFA8");
    virtual ~TUnk7F06FFA8();

    TUINT8 m_aUnk174[0x208]; // 0x174
};

#endif
