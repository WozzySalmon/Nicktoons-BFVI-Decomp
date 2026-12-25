#ifndef GAME_AMENUBACKGROUND_H
#define GAME_AMENUBACKGROUND_H

#include "toshi/TSingleton.h"
#include "toshi/TTRB.h"
#include "game/AMenuVortex.h"
#include "game/T2GUIRectangle.h"

class AMenuBackground;

template <> class TSingleton<AMenuBackground> {
public:
    TSingleton();
    ~TSingleton();

    static AMenuBackground *ms_pSingleton;
};

struct AEndLevelRequest {
    AEndLevelRequest();

    TINT m_iShow; // 0x0
    TINT m_iNext; // 0x4
};

// The front end's data ("Main" in data/gui/frontendmenudata.trb).
struct AFrontEndMenuData {
    TUINT8 m_aUnk00[0x4C];
    TFLOAT m_afColour[3]; // 0x4C: red, green, blue
};

// Holds the front end's data and what is behind the menus (0xA0 bytes).
class AMenuBackground : public TSingleton<AMenuBackground> {
public:
    // m_iType: what is behind the menus
    enum {
        Type_None = 0,
        Type_Unk1 = 1,
        Type_Unk2 = 2,
        Type_Movie = 3
    };

    AMenuBackground();

    void Destroy();
    void LoadData();
    void FreeData();
    void SetEndLevel(TINT a_iUnk4, TINT a_iUnk8);
    void SetShowEndLevel(TINT a_iUnk4);
    void ShowType1();
    void HideType1();
    void ShowType2();
    void HideType2();
    void ShowMovie();
    void HideMovie();
    void Hide();
    void Show();
    void Create();
    void OnRender();
    void ShowForState(TINT a_iState);
    void SetType(TINT a_iType);
    void Update(TFLOAT a_fDeltaTime);

    AEndLevelRequest m_oEndLevel;     // 0x4
    TTRB *m_pTRB;              // 0xC
    AFrontEndMenuData *m_pData; // 0x10
    T2GUIRectangle m_oBackdrop;     // 0x14
    TINT m_iType;              // 0x8C
    TBOOL m_bShown;            // 0x90
    AMenuVortex *m_pVortex;    // 0x94
    TINT m_iShowsType1;             // 0x98

    virtual ~AMenuBackground();
};

#endif
