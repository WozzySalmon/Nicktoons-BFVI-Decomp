#ifndef GAME_AMESSAGEBOX_H
#define GAME_AMESSAGEBOX_H

#include "game/ACostumeCostMessage.h"
#include "game/AGUIFadeAnimation.h"
#include "game/AGUIMessageMenu.h"
#include "game/TStaticSingleton.h"

class TTRB;
struct AAnimatedValueSettings;

// The box at the bottom of the screen with a message or what something still
// costs (0xFBC bytes), kept in lbl_80135248. Code in game/AMessageBox.cpp.
class AMessageBox : public TStaticSingleton<AMessageBox> {
public:
    enum STATE {
        STATE_FadeIn,
        STATE_FadeOut,
        STATE_Shown,
        STATE_Hidden
    };

    enum {
        MAX_COSTS = 4
    };

    // Its data, from data/gui/popuptextboxdata.trb.
    struct Data {
        TUINT8 m_aUnk00[4];
        TFLOAT m_fBottomMargin;       // 0x4: how far it is from the bottom
        TFLOAT m_fFadeInTime;  // 0x8
        TFLOAT m_fFadeOutTime; // 0xC
    };

    // What is shown later.
    struct Cost {
        TINT m_iCount;
        TINT m_iPickup;
        TINT m_iTrophy;
    };

    AMessageBox();
    virtual ~AMessageBox();

    void LoadTRB();
    void UnloadTRB();
    void Init();
    // Shows a text; it stays as long as it takes to read.
    void ShowText(TINT a_iText, TFLOAT a_fUnk);
    // How many more of a type something still costs.
    void ShowCost(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy);
    void HideText();
    void UnhideText();
    void ShowText(const TWCHAR *a_wszText, TFLOAT a_fUnk);
    void Update(TFLOAT a_fDeltaTime);
    void GetFade(TINT a_eState, AAnimatedValueSettings &a_rSettings);
    void SetState(TINT a_eState);
    // How far its top is from the bottom of the screen.
    TFLOAT GetTop();
    // How long a text takes to read, in the game's language.
    TFLOAT GetReadTime(const TWCHAR *a_wszText);

    TBOOL IsShown() const TSTRIPPED;

    static AMessageBox *ms_pSingleton __asm__("lbl_80135248");

    AGUIMessageMenu m_oText;        // 0x4
    TFLOAT m_fTime;              // 0x26C: that it is still shown
    TINT m_eState;               // 0x270
    AGUIFadeAnimation m_oFade;        // 0x274
    TWCHAR m_awText[0x100];      // 0x2EC
    TTRB *m_pTRB;                // 0x4EC
    Data *m_pData;               // 0x4F0
    ACostumeCostMessage m_oCost;        // 0x4F4
    Cost m_aCosts[MAX_COSTS];    // 0xF84: that come after this one
    TINT m_iNumCosts;            // 0xFB4
};

inline TBOOL AMessageBox::IsShown() const { return m_eState != STATE_Hidden; }

extern AMessageBox *lbl_80135248 __asm__("lbl_80135248");

#endif
