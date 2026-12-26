#ifndef GAME_ACHEATSMENUSTATE_H
#define GAME_ACHEATSMENUSTATE_H

#include "game/ABaseMenuState.h"

class AGUIMenuChoice;

// The menu that turns the cheats on and off (0x15E4 bytes). Code in
// game/ACheatsMenuState.cpp.
class ACheatsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen: one for each cheat of ACheatManager
    enum {
        CHOICE_Cheat1,
        CHOICE_Cheat2,
        CHOICE_Cheat3,
        CHOICE_Cheat4,
        CHOICE_Cheat5,
        CHOICE_EnterCode
    };

    enum {
        NUM_CHEATS = 5
    };

    ACheatsMenuState();
    virtual ~ACheatsMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    void ClearItems();
    // The choice for a cheat that is on or not, and back.
    TINT GetChoice(TINT a_iOn);
    TINT GetOn(TINT a_iChoice);
    // After trying to save.
    void OnSaved(TBOOL a_bDone);

    AGUIMenuChoice *m_apItems[NUM_CHEATS]; // 0x15CC: TNULL for a cheat not found yet
    TINT m_iSaveState;                       // 0x15E0: 1 done, 2 under way
};

#endif
