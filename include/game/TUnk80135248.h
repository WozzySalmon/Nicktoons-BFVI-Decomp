#ifndef GAME_TUNK80135248_H
#define GAME_TUNK80135248_H

#include "game/TUnk7F062ED0.h"
#include "game/TUnk7F06F378.h"
#include "game/TUnk7F07237C.h"
#include "game/TUnkSingletonBase.h"

class TTRB;
struct TUnk7F0676F4;

// The box at the bottom of the screen with a message or what something still
// costs (0xFBC bytes), kept in lbl_80135248. Code in game/Unk7F076314.cpp.
class TUnk80135248 : public TUnkSingletonBase<TUnk80135248> {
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
        TFLOAT m_fUnk04;       // 0x4: how far it is from the bottom
        TFLOAT m_fFadeInTime;  // 0x8
        TFLOAT m_fFadeOutTime; // 0xC
    };

    // What is shown later.
    struct Cost {
        TINT m_iCount;
        TINT m_iPickup;
        TINT m_iTrophy;
    };

    TUnk80135248();
    virtual ~TUnk80135248();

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
    void GetFade(TINT a_eState, TUnk7F0676F4 &a_rSettings);
    void SetState(TINT a_eState);
    // How far its top is from the bottom of the screen.
    TFLOAT GetTop();
    // How long a text takes to read, in the game's language.
    TFLOAT GetReadTime(const TWCHAR *a_wszText);

    TBOOL IsShown() const TSTRIPPED;

    static TUnk80135248 *ms_pSingleton __asm__("lbl_80135248");

    TUnk7F07237C m_oText;        // 0x4
    TFLOAT m_fTime;              // 0x26C: that it is still shown
    TINT m_eState;               // 0x270
    TUnk7F06F378 m_oFade;        // 0x274
    TWCHAR m_awText[0x100];      // 0x2EC
    TTRB *m_pTRB;                // 0x4EC
    Data *m_pData;               // 0x4F0
    TUnk7F062ED0 m_oCost;        // 0x4F4
    Cost m_aCosts[MAX_COSTS];    // 0xF84: that come after this one
    TINT m_iNumCosts;            // 0xFB4
};

inline TBOOL TUnk80135248::IsShown() const { return m_eState != STATE_Hidden; }

extern TUnk80135248 *lbl_80135248 __asm__("lbl_80135248");

#endif
