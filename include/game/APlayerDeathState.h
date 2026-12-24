#ifndef GAME_APLAYERDEATHSTATE_H
#define GAME_APLAYERDEATHSTATE_H

#include "game/AGameState.h"
#include "game/ALoadingText.h"

// Fades out when the players have died, and waits for the level to start again
// (0x3B4 bytes). Code in game/APlayerDeathState.cpp.
class APlayerDeathState : public AGameState {
    TDECLARE_CLASS();

public:
    // m_iState
    enum {
        State_Done = -1,
        State_FadingOut = 0,
        State_Restarting = 1,
        State_Loading = 2,
        State_FadingIn = 3
    };

    APlayerDeathState(TFLOAT a_fFadeTime = 1.0f);
    virtual ~APlayerDeathState();
    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual TBOOL CanActivateConsoleState() { return TFALSE; }
    virtual TINT CheckForControllerRemoval() { return TTRUE; }
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_iState;        // 0x2C
    TFLOAT m_fTime;       // 0x30: in this state
    TFLOAT m_fFadeTime;   // 0x34
    ALoadingText m_oText; // 0x38: "loading"
};

#endif
