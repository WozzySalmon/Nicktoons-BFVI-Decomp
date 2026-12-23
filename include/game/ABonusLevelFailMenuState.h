#ifndef GAME_ABONUSLEVELFAILMENUSTATE_H
#define GAME_ABONUSLEVELFAILMENUSTATE_H

#include "game/ABaseMenuState.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk80135098.h"
#include "toshi/TString16.h"

// Shown when a player loses a bonus level's round (0x1780 bytes). Code in
// game/Unk7F059390.cpp.
class ABonusLevelFailMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonusLevelFailMenuState(TINT a_iRound, TINT a_iPlayer);
    virtual ~ABonusLevelFailMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TUnk80135098Controller m_oController; // 0x15CC: the player's
    TString16 m_strTitle;                 // 0x15D4
    TString16 m_strText;                  // 0x15E0
    TUnk7F008A70 m_oUnk15EC;              // 0x15EC
    TUnk7F071B74 m_oText;                 // 0x160C
};

#endif
