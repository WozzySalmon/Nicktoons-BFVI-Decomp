#ifndef GAME_TUNK800CFEA0_H
#define GAME_TUNK800CFEA0_H

#include "toshi/Defines.h"

// A global object of 0xCC bytes (lbl_800CFEA0), cleared by its constructor.
// Not identified yet, as in Nicktoons Unite (TUnk8012EF50).
class TUnk800CFEA0 {
public:
    TUnk800CFEA0();
    ~TUnk800CFEA0();

    TINT m_iUnk00;         // 0x0
    TUINT8 m_aUnk04[0xC8]; // 0x4
};

extern TUnk800CFEA0 lbl_800CFEA0;

#endif
