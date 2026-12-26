#ifndef GAME_ACHOOSEPLAYERSSTATE_H
#define GAME_ACHOOSEPLAYERSSTATE_H

#include "game/ABaseMenuState.h"

class AGUIButton;

// Which asks for one or two players.
class AChoosePlayersState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen
    enum {
        CHOICE_OnePlayer,
        CHOICE_TwoPlayers
    };

    AChoosePlayersState();
    virtual ~AChoosePlayersState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    AGUIButton *m_pOne;   // 0x15CC
    AGUIButton *m_pTwo;   // 0x15D0: off while there is one controller
    TINT m_iPlayers;        // 0x15D4
};

#endif
