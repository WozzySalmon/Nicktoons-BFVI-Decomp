#ifndef GAME_ABONUSLEVELROUNDS_H
#define GAME_ABONUSLEVELROUNDS_H

#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "toshi/T2Array.h"
#include "toshi/TString16.h"

// Parts of the bonus levels' screens.

// A time (0x364 bytes): its minutes and seconds, and its hundredths. Code in
// game/ATimeText.cpp.
class ATimeText : public T2GUIElement {
public:
    enum {
        PART_Seconds,
        PART_Hundredths,
        NUM_PARTS
    };

    struct Part {
        Part();

        AGUIText m_oText; // 0x0
        TString16 m_strText;  // 0x174
        TFLOAT m_fScale;      // 0x180
        TFLOAT m_fGap;        // 0x184: before it
    };

    ATimeText();
    virtual ~ATimeText();

    // A time in seconds, or -1 for none.
    void SetTime(TFLOAT a_fTime);
    void SplitTime(TFLOAT a_fTime, TINT &a_riMinutes, TINT &a_riSeconds, TINT &a_riHundredths);
    void SetStyle(const AGUITextStyle *a_pStyle);

    T2Array<Part, NUM_PARTS> m_aParts; // 0x54
};

// Which of the three rounds a player has won (0x5B8 bytes). Code in
// game/ABonusLevelRounds.cpp.
class ABonusLevelRounds : public T2GUIElement {
public:
    enum {
        NUM_ROUNDS = 3
    };

    struct Round {
        Round();

        AGUIPicture m_oPicture; // 0x0
        T2GUIElement m_oArea;    // 0x16C: keeps its place while the picture grows
        TFLOAT m_fScale;         // 0x1C0
        TFLOAT m_fGap;           // 0x1C4: before it
        TBOOL m_bWon;            // 0x1C8
    };

    ABonusLevelRounds();
    virtual ~ABonusLevelRounds();

    void SetWon(TBOOL a_bWon1, TBOOL a_bWon2, TBOOL a_bWon3);
    AAnimatedValueSettings GetAnimation();
    // Starts the animation of the won rounds.
    void Play();

    T2Array<Round, NUM_ROUNDS> m_aRounds; // 0x54
};

// The times of a bonus level: the time so far, and the other player's to beat
// (0x794 bytes). Code in game/ABonusLevelTimes.cpp.
class ABonusLevelTimes : public T2GUIElement {
public:
    enum {
        TIME_Now,
        TIME_ToBeat,
        NUM_TIMES
    };

    ABonusLevelTimes();
    virtual ~ABonusLevelTimes();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Init();
    void ShowTimes();
    void GetPosition(TINT a_iTime, TFLOAT &a_rfX, TFLOAT &a_rfY);

    T2Array<ATimeText, NUM_TIMES> m_aTimes; // 0x54
    T2GUIRectangle m_oPicture;                   // 0x71C
};

#endif
