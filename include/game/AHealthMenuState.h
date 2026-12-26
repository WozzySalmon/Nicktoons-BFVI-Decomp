#ifndef GAME_AHEALTHMENUSTATE_H
#define GAME_AHEALTHMENUSTATE_H

#include "game/AGameState.h"

class AHealthMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    // m_iState
    enum {
        STATE_FadeIn,
        STATE_Delay,
        STATE_WaitForButton,
        STATE_Done
    };

    void StopAllSounds() __asm__("StopAllSounds__Fv");
    AHealthMenuState();
    virtual ~AHealthMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    TBOOL ShowTextAfterDelay(TFLOAT a_fDeltaTime);
    TBOOL WaitForButton(TFLOAT a_fDeltaTime);

    TINT m_iState;   // 0x2c
    TFLOAT m_fTimer; // 0x30
};

#endif
