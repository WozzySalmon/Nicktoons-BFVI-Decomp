#ifndef GAME_AFLYTHROUGHSTATE_H
#define GAME_AFLYTHROUGHSTATE_H

#include "game/AGameState.h"
#include "toshi/TString8.h"

// Flies through a level (0x40 bytes). Code in game/AFlythroughState.cpp.
class AFlythroughState : public AGameState {
    TDECLARE_CLASS();

public:
    AFlythroughState(const TCHAR *a_szAnimation = "");
    virtual ~AFlythroughState();

    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval() { return TTRUE; }
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TString8 m_oAnimation; // 0x2C: the camera's animation
    TINT m_iState;         // 0x38
    TINT m_iUnk3C;         // 0x3C
};

#endif
