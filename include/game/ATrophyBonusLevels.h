#ifndef GAME_ATROPHYBONUSLEVELS_H
#define GAME_ATROPHYBONUSLEVELS_H

#include "game/AInputHelper.h"
#include "game/ATrophyPicture.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "toshi/T2Array.h"

// Pages of the trophy viewer.

// The best time of a bonus level (0x3A4 bytes). Code in game/ATrophyBonusLevels.cpp.
class ABonusLevelBestTime : public T2GUIElement {
public:
    ABonusLevelBestTime();
    virtual ~ABonusLevelBestTime();

    void ShowLevel(TINT a_iLevel);
    // Adds an element on the right, with a gap before it.
    void AddRight(T2GUIElement *a_pElement);

    T2GUIElement m_oTimeArea; // 0x54
    AGUIText m_oText;     // 0xA8
    AGUIText m_oTime;     // 0x21C
    TWCHAR m_awTime[10];      // 0x390
};

// The secret places that open a bonus level (0x8EC bytes). Code in
// game/ATrophyBonusLevels.cpp.
class ABonusLevelPlaces : public T2GUIElement {
public:
    enum {
        NUM_PLACES = 4
    };

    ABonusLevelPlaces();
    virtual ~ABonusLevelPlaces();

    void Init();
    void ShowLevel(TINT a_iLevel);
    void AddRight(T2GUIElement *a_pElement);

    T2Array<AGUIPicture, NUM_PLACES> m_aPlaces; // 0x54
    AGUIText m_oText1;              // 0x604
    AGUIText m_oText2;              // 0x778
};

// The bonus levels (0x2750 bytes). Code in game/ATrophyBonusLevels.cpp.
class ATrophyBonusLevels : public T2GUIElement {
public:
    enum {
        NUM_ROWS = 2,
        NUM_COLUMNS = 4,
        NUM_TROPHIES = NUM_ROWS * NUM_COLUMNS,
        NUM_LEVELS = 6
    };

    ATrophyBonusLevels(TFLOAT a_fWidth, TFLOAT a_fHeight, TBOOL *a_pbCanPlay);
    virtual ~ATrophyBonusLevels();
    virtual void Tick(TFLOAT a_fDeltaTime);
    // Selects the first when it is shown.
    virtual void SetVisible(TBOOL a_bVisible);

    void Init();
    TBOOL IsOpen(TINT a_iTrophy);
    void SelectCurrent(TBOOL a_bSelected);
    void SelectTrophy(TINT a_iTrophy, TBOOL a_bSelected);
    void UpdateInput(TFLOAT a_fDeltaTime);
    void PlayMoveSound();
    TFLOAT GetAngle(TINT a_iTrophy);
    void GetPosition(TINT a_iTrophy, TFLOAT &a_rfX, TFLOAT &a_rfY);

    TINT m_iRow;                                    // 0x54
    TINT m_iColumn;                                 // 0x58
    T2Array<ATrophyPicture, NUM_TROPHIES> m_aTrophies; // 0x5C
    AInputHelper m_oInput;                          // 0x1A9C
    ABonusLevelBestTime m_oTime;                           // 0x1ABC
    ABonusLevelPlaces m_oPlaces;                         // 0x1E60
    TBOOL *m_pbCanPlay;                             // 0x274C: whether the selected level can be played
};

// The price of a costume (0x7F0 bytes). Code in game/ATrophyCostumes.cpp.
class ACostumePrice : public T2GUIElement {
public:
    ACostumePrice();
    virtual ~ACostumePrice();

    void Init();
    void ShowPrice(TINT a_iCount, const TCHAR *a_szPicture);
    void AddRight(T2GUIElement *a_pElement);

    AGUIPicture m_oPicture;   // 0x54
    AGUIText m_oText1;     // 0x1C0
    AGUIText m_oCount;     // 0x334
    AGUIText m_oText2;     // 0x4A8
    AGUIText m_oText3;     // 0x61C
    T2GUIElement m_oCountArea; // 0x790
    TWCHAR m_awCount[5];      // 0x7E4
};

// The costumes. Code in game/ATrophyCostumes.cpp.
class ATrophyCostumes : public T2GUIElement {
public:
    enum {
        NUM_ROWS = 2,
        NUM_COLUMNS = 3,
        NUM_TROPHIES = NUM_ROWS * NUM_COLUMNS
    };

    ATrophyCostumes(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~ATrophyCostumes();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetVisible(TBOOL a_bVisible);

    void Init();
    TBOOL IsUnlocked(TINT a_iTrophy);
    TBOOL IsCurrentUnlocked();
    void SelectCurrent(TBOOL a_bSelected);
    void SelectTrophy(TINT a_iTrophy, TBOOL a_bSelected);
    void UpdateInput(TFLOAT a_fDeltaTime);
    void PlayMoveSound();
    TFLOAT GetAngle(TINT a_iTrophy);
    void GetPosition(TINT a_iTrophy, TFLOAT &a_rfX, TFLOAT &a_rfY);

    TINT m_iRow;                                    // 0x54
    TINT m_iColumn;                                 // 0x58
    T2Array<ATrophyPicture, NUM_TROPHIES> m_aTrophies; // 0x5C
    AInputHelper m_oInput;                          // 0x140C
    AGUIText m_oText;                           // 0x142C
    ACostumePrice m_oPrice;                          // 0x15A0
};

#endif
