#ifndef GAME_TUNK7F05CF2C_H
#define GAME_TUNK7F05CF2C_H

#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F071B74.h"
#include "toshi/T2Array.h"
#include "toshi/TString16.h"

// Parts of the bonus levels' screens.

// A time (0x364 bytes): its minutes and seconds, and its hundredths. Code in
// game/Unk7F05CF7C.cpp.
class TUnk7F05CFEC : public T2GUIElement {
public:
    enum {
        PART_Seconds,
        PART_Hundredths,
        NUM_PARTS
    };

    struct Part {
        Part();

        TUnk7F071B74 m_oText; // 0x0
        TString16 m_strText;  // 0x174
        TFLOAT m_fScale;      // 0x180
        TFLOAT m_fGap;        // 0x184: before it
    };

    TUnk7F05CFEC();
    virtual ~TUnk7F05CFEC();

    // A time in seconds, or -1 for none.
    void SetTime(TFLOAT a_fTime);
    void SplitTime(TFLOAT a_fTime, TINT &a_riMinutes, TINT &a_riSeconds, TINT &a_riHundredths);
    void SetStyle(const TUnk7F071B74Style *a_pStyle);

    T2Array<Part, NUM_PARTS> m_aParts; // 0x54
};

// Which of the three rounds a player has won (0x5B8 bytes). Code in
// game/Unk7F05CBA8.cpp.
class TUnk7F05CF2C : public T2GUIElement {
public:
    enum {
        NUM_ROUNDS = 3
    };

    struct Round {
        Round();

        TUnk7F0703CC m_oPicture; // 0x0
        T2GUIElement m_oArea;    // 0x16C: keeps its place while the picture grows
        TFLOAT m_fScale;         // 0x1C0
        TFLOAT m_fGap;           // 0x1C4: before it
        TBOOL m_bWon;            // 0x1C8
    };

    TUnk7F05CF2C();
    virtual ~TUnk7F05CF2C();

    void SetWon(TBOOL a_bWon1, TBOOL a_bWon2, TBOOL a_bWon3);
    TUnk7F0676F4 GetAnimation();
    // Starts the animation of the won rounds.
    void Play();

    T2Array<Round, NUM_ROUNDS> m_aRounds; // 0x54
};

// The times of a bonus level: the time so far, and the other player's to beat
// (0x794 bytes). Code in game/Unk7F05B768.cpp.
class TUnk7F05B768 : public T2GUIElement {
public:
    enum {
        TIME_Now,
        TIME_ToBeat,
        NUM_TIMES
    };

    TUnk7F05B768();
    virtual ~TUnk7F05B768();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Init();
    void ShowTimes();
    void GetPosition(TINT a_iTime, TFLOAT &a_rfX, TFLOAT &a_rfY);

    T2Array<TUnk7F05CFEC, NUM_TIMES> m_aTimes; // 0x54
    T2GUIRectangle m_oPicture;                   // 0x71C
};

#endif
