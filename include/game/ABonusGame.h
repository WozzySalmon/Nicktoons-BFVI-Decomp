#ifndef GAME_ABONUSGAME_H
#define GAME_ABONUSGAME_H

#include "game/ABonusLevelRounds.h"
#include "game/ABonusLevelTimer.h"
#include "toshi/T2GUITextBox.h"
#include "toshi/TStaticSingleton.h"
#include "toshi/T2Array.h"

class ABaseEntity;
class ABaseMenuState;
class TTRB;
class ATRBLoaderJob;

// "Main" in data/BonusLevelData.trb: the levels that have rounds
struct ABonusGameLevel {
    TBOOL m_bBonusLevel;  // 0x0
    TFLOAT m_fTimeLimit;  // 0x4: of a round
    TINT m_iUnused8;         // 0x8
    TINT m_iUnusedC;         // 0xC
};

struct ABonusGameData {
    const TCHAR *m_szName; // 0x0: "BonusLevelData"; not read
    ABonusGameLevel m_aRecords[1];
};

// The bonus game that is played (0xB40 bytes): the players take turns, in
// three rounds. Code in game/ABonusGame.cpp.
class ABonusGame : public TStaticSingleton<ABonusGame> {
public:
    enum {
        NUM_PLAYERS = 2,
        NUM_ROUNDS = 3,
        MAX_TEXT = 32
    };

    enum STATE {
        STATE_None,
        STATE_WaitFirst,   // a few frames
        STATE_ChangePlayer,
        STATE_Ready,       // asks the player to get ready
        STATE_WaitReady,
        STATE_SkipToRound,
        STATE_Wait,        // a few frames
        STATE_Countdown,
        STATE_Playing
    };

    ABonusGame();
    ~ABonusGame();

    // Loads the levels' data, and is it there?
    void Load(const TCHAR *a_szPath);
    TBOOL IsLoaded();
    void SetLevel(TINT a_iLevel);
    // Starts a round; with a_bFirst it is the first one.
    void Start(TBOOL a_bFirst);
    void AddTime(TFLOAT a_fTime);
    // The level ends.
    void Stop();
    void Update(TFLOAT a_fDeltaTime);
    // A player reaches the end.
    void EndRound(ABaseEntity *a_pEntity, TINT a_iMessage);
    // Goes on after a round, with the next player or round or to the results.
    void Next();
    void NextPlayer();
    // Puts the players back where the round starts.
    void ResetRound();
    // Keeps the time of all rounds if it is the best.
    void SaveTime();
    // The best time of a bonus level.
    void GetBestTime(TINT a_iTrophy, TINT &a_riMinutes, TINT &a_riSeconds);
    void PushMenuState(ABaseMenuState *a_pState, TINT a_iValue);
    // Gives the character to the player whose turn it is.
    void ChangePlayer();
    // A player's time of a round, or -1.
    TFLOAT GetTime(TINT a_iPlayer, TINT a_iRound);
    TBOOL HasTime(TINT a_iPlayer, TINT a_iRound);
    // Whether the others have a time too.
    TBOOL HaveOthersTime(TINT a_iPlayer, TINT a_iRound);
    // The player who won a round, or -1.
    TINT GetRoundWinner(TINT a_iRound);
    TBOOL GetWinner();
    // Plays it again from the start.
    void Restart();
    void ResetPlayers();

    static ABonusGame *ms_pSingleton;

    ATRBLoaderJob *m_pLoadJob;      // 0x4
    TTRB *m_pTRB;                   // 0x8
    ABonusGameData *m_pMain;      // 0xC
    ABonusGameLevel *m_pLevel;   // 0x10
    TINT m_iRound;                  // 0x14
    TINT m_iFrames;                 // 0x18: of a state that waits
    TBOOL m_bKeepRound;                 // 0x1C: goes on at the round it was in
    TBOOL m_bRoundOver;             // 0x20
    TINT m_iBonusLevel;             // 0x24: the number of the bonus level, or negative
    TINT m_iPlayer;                 // 0x28: whose turn it is
    TFLOAT m_aafTimes[NUM_PLAYERS][NUM_ROUNDS]; // 0x2C: -1.0f without one
    TFLOAT m_fTime;                 // 0x44
    TFLOAT m_fTimeLimit;            // 0x48
    TINT m_iUnused4C;                  // 0x4C
    TINT m_iNumKills;                  // 0x50: what a player has picked up?
    TUINT m_eState;                 // 0x54: STATE
    ABonusLevelTimer m_oTimer;          // 0x58
    ABonusLevelTimes m_oTimes;          // 0x234
    TWCHAR m_wszText1[MAX_TEXT];    // 0x9C8
    T2GUITextBox m_oText1;          // 0xA08
    TWCHAR m_wszText2[MAX_TEXT];    // 0xA84
    T2GUITextBox m_oText2;          // 0xAC4
};

#endif
