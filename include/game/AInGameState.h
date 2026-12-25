#ifndef GAME_AINGAMESTATE_H
#define GAME_AINGAMESTATE_H

#include "game/AGameState.h"
#include "game/ALevelInput.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class APlayerDebugDisplay;

// A running level (0xB0 bytes): updates everything in it. Code in
// game/AInGameState.cpp.
class AInGameState : public AGameState {
    TDECLARE_CLASS();

public:
    enum {
        STATE_Start,
        STATE_Start2,
        STATE_Running,
        STATE_FadeOut
    };

    AInGameState();
    virtual ~AInGameState();
    virtual TBOOL WasControllerRemoved();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval() { return m_bFadedIn; }
    virtual TINT PauseOnControllerReinserted() { return 1; }

    // TTRUE when the level has to end.
    TBOOL UpdateRunning(TFLOAT a_fDeltaTime);
    // For the debug option: where the mouse was clicked is where the player goes.
    void UpdateMouseClick();

    TBOOL m_bEnd;             // 0x2C
    TINT m_iUnused30;            // 0x30
    TINT m_iUnused34;            // 0x34
    TINT m_iState;            // 0x38
    ALevelInput m_oButtons;  // 0x3C
    APlayerDebugDisplay *m_pPlayerDebug;   // 0x60
    TString8 m_strLevel;      // 0x64
    TBOOL m_bHasTarget;       // 0x70: of the mouse
    TVector4 m_vTarget;       // 0x80
    TBOOL m_bWaiting;         // 0x90: black until the level is ready
    TFLOAT m_fWait;           // 0x94
    TBOOL m_bToMainMenu;      // 0x98
    TBOOL m_bLastMovie;           // 0x9C
    TBOOL m_bFadedIn;         // 0xA0
};

#endif
