#ifndef GAME_ACONFIRMLOADLEVELSTATE_H
#define GAME_ACONFIRMLOADLEVELSTATE_H

#include "game/ABaseMenuState.h"
#include "toshi/TString8.h"

// Asks whether to go to a level. Code in game/AConfirmLoadLevelState.cpp.
class AConfirmLoadLevelState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AConfirmLoadLevelState();
    AConfirmLoadLevelState(const TCHAR *a_szLevel);
    virtual ~AConfirmLoadLevelState();

    virtual TBOOL WasControllerRemoved();
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval();

    TString8 m_oUnk15CC; // 0x15CC: the level's name
};

#endif
