#ifndef GAME_AMENUBACKGROUND_H
#define GAME_AMENUBACKGROUND_H

#include "toshi/TSingleton.h"
#include "toshi/TTRB.h"
#include "game/AMenuVortex.h"
#include "toshi/T2GUIRectangle.h"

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
    const TCHAR *m_szName;         // 0x0: "FrontEndMenu"; not read
    // Of an older background; the game reads none of these.
    const TCHAR *m_aszPictures[2]; // 0x4: "bg1", twice
    TFLOAT m_afUnused0C[13];       // 0xC: 1.7, 0.5, 33, 90, 2, 2, 2, 2, 1024, 1024, 0.6, 0.6, 0.3
    TFLOAT m_afUnusedColour[3];    // 0x40: red, green, blue, by its place and values
    TFLOAT m_afColour[3];          // 0x4C: red, green, blue
};

// Holds the front end's data and what is behind the menus (0xA0 bytes).
class AMenuBackground : public TSingleton<AMenuBackground> {
public:
    // m_iType: what is behind the menus
    enum {
        Type_None = 0,
        Type_Vortex1 = 1,
        Type_Vortex2 = 2,
        Type_Movie = 3
    };

    AMenuBackground();

    void Destroy();
    void LoadData();
    void FreeData();
    void SetEndLevel(TINT a_iShow, TINT a_iNext);
    void SetShowEndLevel(TINT a_iShow);
    void ShowVortex1();
    void HideVortex1();
    void ShowVortex2();
    void HideVortex2();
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
    TINT m_iShowsVortex1;           // 0x98

    virtual ~AMenuBackground();
};

#endif
