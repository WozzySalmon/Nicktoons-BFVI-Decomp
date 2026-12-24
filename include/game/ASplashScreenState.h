#ifndef GAME_ASPLASHSCREENSTATE_H
#define GAME_ASPLASHSCREENSTATE_H

#include "game/ABaseMenuState.h"
#include "game/AGUIButton.h"

// "Press start" and then the main menu or, if nobody does, a movie. Code in
// game/ASplashScreenState.cpp.
class ASplashScreenState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iNext
    enum {
        Next_None = 0,
        Next_MainMenu = 1,
        Next_Movie = 2
    };

    ASplashScreenState();
    virtual ~ASplashScreenState() {}
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TINT m_iNext;         // 0x15CC
    AGUIButton m_oText; // 0x15D0
    TFLOAT m_fTime;       // 0x1934
};

#endif
