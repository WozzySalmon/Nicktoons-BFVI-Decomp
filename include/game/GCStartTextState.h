#ifndef GAME_GCSTARTTEXTSTATE_H
#define GAME_GCSTARTTEXTSTATE_H

#include "game/GCSaveLoadState.h"
#include "game/AInputHelper.h"

// The job before the first load (0x1380 bytes): it shows the text a_iText for
// a_fTime seconds, then waits a_fTime2 seconds for a button and starts
// GCCheckCardState. Code in game/GCStartTextState.cpp.
class GCStartTextState : public GCSaveLoadState {
public:
    GCStartTextState(TINT a_iText, TINT a_iAlign, TFLOAT a_fTime, TFLOAT a_fTime2);
    virtual ~GCStartTextState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);

    AInputHelper m_oButtons; // 0x1354
    TFLOAT m_fTime;          // 0x1374: the time left
    TFLOAT m_fTime2;         // 0x1378
    TBOOL m_bWaiting;        // 0x137C: waiting for a button
};

#endif
