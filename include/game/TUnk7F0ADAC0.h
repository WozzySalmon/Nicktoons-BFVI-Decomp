#ifndef GAME_TUNK7F0ADAC0_H
#define GAME_TUNK7F0ADAC0_H

#include "game/GCSaveLoadState.h"
#include "game/TUnk7F008A70.h"

// The job before the first load (0x1380 bytes): it shows the text a_iText for
// a_fTime seconds, then waits a_fTime2 seconds for a button and starts
// TUnk7F0A9044. Code in game/Unk7F0ADAC0.cpp.
class TUnk7F0ADAC0 : public GCSaveLoadState {
public:
    TUnk7F0ADAC0(TINT a_iText, TINT a_iUnk, TFLOAT a_fTime, TFLOAT a_fTime2) __asm__("fn_7F0ADAC0");
    virtual ~TUnk7F0ADAC0();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);

    TUnk7F008A70 m_oButtons; // 0x1354
    TFLOAT m_fTime;          // 0x1374: the time left
    TFLOAT m_fTime2;         // 0x1378
    TBOOL m_bWaiting;        // 0x137C: waiting for a button
};

#endif
