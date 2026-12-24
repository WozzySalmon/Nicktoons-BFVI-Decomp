#ifndef GAME_AAUTOSAVEWAITSTATE_H
#define GAME_AAUTOSAVEWAITSTATE_H

#include "game/AGameState.h"
#include "game/AGUIMessageMenu.h"

// Shows a text until the autosave is done (0x298 bytes). Code in
// game/AAutosaveWaitState.cpp.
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

    AGUIMessageMenu m_oText; // 0x2C
    TINT m_iOldMask; // 0x294
};

#endif
