#ifndef GAME_ABONUSLEVELSUCCEEDTIMEMENUSTATE_H
#define GAME_ABONUSLEVELSUCCEEDTIMEMENUSTATE_H

#include "game/ABaseMenuState.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F05CF2C.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk80135098.h"
#include "toshi/T2Array.h"
#include "toshi/TString16.h"

// The time a player needed for a round of a bonus level (0x2D34 bytes). Code
// in game/Unk7F05AB7C.cpp.
class ABonusLevelSucceedTimeMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    enum {
        NUM_PLAYERS = 2,
        NUM_ROUNDS = 3,
        NUM_ELEMENTS = 7
    };

    struct TextLine {
        TextLine();

        TString16 m_strText;  // 0x0
        TUnk7F071B74 m_oText; // 0xC
    };

    // What is shown of a player.
    struct PlayerLine : public TextLine {
        PlayerLine();

        TUnk7F05CFEC m_oTime;   // 0x180
        TUnk7F05CF2C m_oRounds; // 0x4E4
    };

    ABonusLevelSucceedTimeMenuState(TINT a_iRound, TINT a_iPlayer, TFLOAT a_fTime);
    virtual ~ABonusLevelSucceedTimeMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    void Init(TINT a_iRound, TINT a_iPlayer, TFLOAT a_fTime);
    void GetElementPosition(TINT a_iElement, TFLOAT &a_rfX, TFLOAT &a_rfY);
    void RemoveElements();

    TUnk80135098Controller m_oController;     // 0x15CC: the player's
    TString16 m_strTitle;                     // 0x15D4
    TUnk7F008A70 m_oInput;                    // 0x15E0
    T2Array<TUnk7F18BD34 *, NUM_ELEMENTS> m_apElements; // 0x1600
    TextLine m_oRound;                        // 0x161C
    T2Array<PlayerLine, NUM_PLAYERS> m_aPlayers;     // 0x179C
    TUnk7F18BD34 m_oBox;                      // 0x2CD4
    TBOOL m_bLast;                            // 0x2D28: one player's last round
    TBOOL m_bLeave;                           // 0x2D2C
    TINT m_iAnswer;                           // 0x2D30: whether to leave
};

#endif
