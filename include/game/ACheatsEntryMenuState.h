#ifndef GAME_ACHEATSENTRYMENUSTATE_H
#define GAME_ACHEATSENTRYMENUSTATE_H

#include "game/ABaseMenuState.h"
#include "game/TUnk7F05FBD0.h"

// The screen for the cheats' codes (0xB274 bytes). Code in
// game/Unk7F06439C.cpp.
class ACheatsEntryMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ACheatsEntryMenuState();
    virtual ~ACheatsEntryMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    TUnk7F05FBD0 m_oScreen; // 0x15CC
    AInputHelper m_oInput;  // 0xB254
};

#endif
