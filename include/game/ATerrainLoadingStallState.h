#ifndef GAME_ATERRAINLOADINGSTALLSTATE_H
#define GAME_ATERRAINLOADINGSTALLSTATE_H

#include "game/AGameState.h"
#include "game/ALoadingText.h"

// Stops the game until the terrain under the players is loaded (0x3AC bytes).
// Code in game/ATerrainLoadingStallState.cpp.
class ATerrainLoadingStallState : public AGameState {
    TDECLARE_CLASS();

public:
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    ATerrainLoadingStallState();
    virtual ~ATerrainLoadingStallState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    ALoadingText m_oText; // 0x2C
    TINT m_iOldMask;      // 0x3A8
};

#endif
