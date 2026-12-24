#ifndef GAME_ABONUSLEVELRESULTSMENUSTATE_H
#define GAME_ABONUSLEVELRESULTSMENUSTATE_H

#include "game/ABaseMenuState.h"
#include "game/AInputHelper.h"
#include "game/ABonusLevelRounds.h"
#include "game/AGUIText.h"
#include "toshi/T2Array.h"
#include "toshi/TString16.h"

// The results of a bonus level that two players played (0x24D4 bytes). Code in
// game/ABonusLevelResultsMenuState.cpp.
class ABonusLevelResultsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    enum {
        NUM_PLAYERS = 2,
        NUM_ROUNDS = 3,
        NUM_ELEMENTS = 4
    };

    struct TextLine {
        TextLine();

        TString16 m_strText;  // 0x0
        AGUIText m_oText; // 0xC
    };

    // What is shown of a player.
    struct PlayerLine : public TextLine {
        PlayerLine();

        ABonusLevelRounds m_oRounds; // 0x180
    };

    ABonusLevelResultsMenuState();
    virtual ~ABonusLevelResultsMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    void Init();
    void GetElementPosition(TINT a_iElement, TFLOAT &a_rfX, TFLOAT &a_rfY);
    void RemoveElements();

    TString16 m_strTitle;                     // 0x15CC
    AInputHelper m_oInput;                    // 0x15D8
    T2Array<T2GUIElement *, NUM_ELEMENTS> m_apElements; // 0x15F8
    T2Array<PlayerLine, NUM_PLAYERS> m_aPlayers;     // 0x1608
    T2GUIElement m_oBox;                      // 0x2478
    TBOOL m_bLeave;                           // 0x24CC
    TINT m_iAnswer;                           // 0x24D0: whether to leave
};

#endif
