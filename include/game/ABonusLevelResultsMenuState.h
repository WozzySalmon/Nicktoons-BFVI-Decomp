#ifndef GAME_ABONUSLEVELRESULTSMENUSTATE_H
#define GAME_ABONUSLEVELRESULTSMENUSTATE_H

#include "game/ABaseMenuState.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F05CF2C.h"
#include "game/TUnk7F071B74.h"
#include "toshi/T2Array.h"
#include "toshi/TString16.h"

// The results of a bonus level that two players played (0x24D4 bytes). Code in
// game/Unk7F05A2B0.cpp.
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
        TUnk7F071B74 m_oText; // 0xC
    };

    // What is shown of a player.
    struct PlayerLine : public TextLine {
        PlayerLine();

        TUnk7F05CF2C m_oRounds; // 0x180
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
    TUnk7F008A70 m_oInput;                    // 0x15D8
    T2Array<TUnk7F18BD34 *, NUM_ELEMENTS> m_apElements; // 0x15F8
    T2Array<PlayerLine, NUM_PLAYERS> m_aPlayers;     // 0x1608
    TUnk7F18BD34 m_oBox;                      // 0x2478
    TBOOL m_bLeave;                           // 0x24CC
    TINT m_iAnswer;                           // 0x24D0: whether to leave
};

#endif
