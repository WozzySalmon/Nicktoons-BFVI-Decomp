#ifndef GAME_ACHEATSENTRYMENUSTATE_H
#define GAME_ACHEATSENTRYMENUSTATE_H

#include "game/ABaseMenuState.h"
#include "game/ACheatPanel.h"

// The screen for the cheats' codes (0xB274 bytes). Code in
// game/ACheatsEntryMenuState.cpp.
class ACheatsEntryMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ACheatsEntryMenuState();
    virtual ~ACheatsEntryMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    ACheatPanel m_oScreen; // 0x15CC
    AInputHelper m_oInput;  // 0xB254
};

#endif
