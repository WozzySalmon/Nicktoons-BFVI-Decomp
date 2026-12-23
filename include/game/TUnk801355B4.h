#ifndef GAME_TUNK801355B4_H
#define GAME_TUNK801355B4_H

#include "toshi/Defines.h"

struct TUnk801355B4Data {
    TUINT8 m_aUnk00[0x94];
    TFLOAT m_fUnk94;
    TFLOAT m_fUnk98;
};

// The object at lbl_801355B4: what all pickups share.
class TUnk801355B4 {
public:
    TUnk801355B4() __asm__("fn_7F13BD70");
    ~TUnk801355B4();

    TINT Unk7F13C330(TUINT8 a_uiType) __asm__("fn_7F13C330");

    TUINT8 m_aUnk00[0x10];
    TUnk801355B4Data *m_pUnk10;
    TINT m_iUnk14; // the particle a picked-up thing gives off
};

extern TUnk801355B4 *lbl_801355B4 __asm__("lbl_801355B4");

#endif
