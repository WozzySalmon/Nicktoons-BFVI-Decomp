#ifndef GAME_ABONUSLEVELPLAYERREADYSTATE_H
#define GAME_ABONUSLEVELPLAYERREADYSTATE_H

#include "game/ABaseMenuState.h"
#include "game/AInputHelper.h"
#include "game/AGUIText.h"
#include "game/AInputManager2.h"
#include "toshi/TString16.h"

// Asks the next player of a bonus level to get ready (0x18F4 bytes). Code in
// game/ABonusLevelPlayerReadyState.cpp.
class ABonusLevelPlayerReadyState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonusLevelPlayerReadyState(TINT a_iRound, TINT a_iPlayer);
    virtual ~ABonusLevelPlayerReadyState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    AInputDeviceHandle m_oController; // 0x15CC: the player's
    TString16 m_strTitle;                 // 0x15D4
    TString16 m_strText;                  // 0x15E0
    AInputHelper m_oButtons;              // 0x15EC
    AGUIText m_oPrompt;               // 0x160C
    AGUIText m_oText;                 // 0x1780
};

#endif
