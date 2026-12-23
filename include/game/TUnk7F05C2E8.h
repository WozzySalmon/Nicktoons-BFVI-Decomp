#ifndef GAME_TUNK7F05C2E8_H
#define GAME_TUNK7F05C2E8_H

#include "game/TUnk7F008A70.h"
#include "game/TUnk7F05D300.h"
#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F071B74.h"
#include "toshi/T2Array.h"

// Pages of the trophy viewer.

// The best time of a bonus level (0x3A4 bytes). Code in game/Unk7F05BB40.cpp.
class TUnk7F05BB40 : public TUnk7F18BD34 {
public:
    TUnk7F05BB40();
    virtual ~TUnk7F05BB40();

    void ShowLevel(TINT a_iLevel);
    // Adds an element on the right, with a gap before it.
    void AddRight(TUnk7F18BD34 *a_pElement);

    TUnk7F18BD34 m_oTimeArea; // 0x54
    TUnk7F071B74 m_oText;     // 0xA8
    TUnk7F071B74 m_oTime;     // 0x21C
    TWCHAR m_awTime[10];      // 0x390
};

// The secret places that open a bonus level (0x8EC bytes). Code in
// game/Unk7F05BB40.cpp.
class TUnk7F05BF0C : public TUnk7F18BD34 {
public:
    enum {
        NUM_PLACES = 4
    };

    TUnk7F05BF0C();
    virtual ~TUnk7F05BF0C();

    void Init();
    void ShowLevel(TINT a_iLevel);
    void AddRight(TUnk7F18BD34 *a_pElement);

    T2Array<TUnk7F0703CC, NUM_PLACES> m_aPlaces; // 0x54
    TUnk7F071B74 m_oText1;              // 0x604
    TUnk7F071B74 m_oText2;              // 0x778
};

// The bonus levels (0x2750 bytes). Code in game/Unk7F05BB40.cpp.
class TUnk7F05C2E8 : public TUnk7F18BD34 {
public:
    enum {
        NUM_ROWS = 2,
        NUM_COLUMNS = 4,
        NUM_TROPHIES = NUM_ROWS * NUM_COLUMNS,
        NUM_LEVELS = 6
    };

    TUnk7F05C2E8(TFLOAT a_fWidth, TFLOAT a_fHeight, TBOOL *a_pbCanPlay);
    virtual ~TUnk7F05C2E8();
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
    T2Array<TUnk7F05D300, NUM_TROPHIES> m_aTrophies; // 0x5C
    TUnk7F008A70 m_oInput;                          // 0x1A9C
    TUnk7F05BB40 m_oTime;                           // 0x1ABC
    TUnk7F05BF0C m_oPlaces;                         // 0x1E60
    TBOOL *m_pbCanPlay;                             // 0x274C: whether the selected level can be played
};

// The price of a costume (0x7F0 bytes). Code in game/Unk7F05DADC.cpp.
class TUnk7F05DADC : public TUnk7F18BD34 {
public:
    TUnk7F05DADC();
    virtual ~TUnk7F05DADC();

    void Init();
    void ShowPrice(TINT a_iCount, const TCHAR *a_szPicture);
    void AddRight(TUnk7F18BD34 *a_pElement);

    TUnk7F0703CC m_oPicture;   // 0x54
    TUnk7F071B74 m_oText1;     // 0x1C0
    TUnk7F071B74 m_oCount;     // 0x334
    TUnk7F071B74 m_oText2;     // 0x4A8
    TUnk7F071B74 m_oText3;     // 0x61C
    TUnk7F18BD34 m_oCountArea; // 0x790
    TWCHAR m_awCount[5];      // 0x7E4
};

// The costumes. Code in game/Unk7F05DADC.cpp.
class TUnk7F05DEE8 : public TUnk7F18BD34 {
public:
    enum {
        NUM_ROWS = 2,
        NUM_COLUMNS = 3,
        NUM_TROPHIES = NUM_ROWS * NUM_COLUMNS
    };

    TUnk7F05DEE8(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~TUnk7F05DEE8();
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
    T2Array<TUnk7F05D300, NUM_TROPHIES> m_aTrophies; // 0x5C
    TUnk7F008A70 m_oInput;                          // 0x140C
    TUnk7F071B74 m_oText;                           // 0x142C
    TUnk7F05DADC m_oPrice;                          // 0x15A0
};

#endif
