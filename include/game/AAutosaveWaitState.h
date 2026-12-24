#ifndef GAME_AAUTOSAVEWAITSTATE_H
#define GAME_AAUTOSAVEWAITSTATE_H

#include "game/AGameState.h"
#include "game/TUnk7F07237C.h"

// Shows a text until the autosave is done (0x298 bytes). Code in
// game/Unk7F03CAF8.cpp.
class AAutosaveWaitState : public AGameState {
    TDECLARE_CLASS();

public:
    AAutosaveWaitState();
    virtual ~AAutosaveWaitState();

    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TUnk7F07237C m_oText; // 0x2C
    TINT m_iOldMask; // 0x294
};

#endif
