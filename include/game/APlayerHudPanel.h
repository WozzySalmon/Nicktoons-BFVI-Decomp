#ifndef GAME_APLAYERHUDPANEL_H
#define GAME_APLAYERHUDPANEL_H

#include "game/AGUIAnimatedPicture.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "game/APlayerHudCounter.h"

class APlayer;

// A player's part of the display (0x1110 bytes): their face, and what they
// have left. Code in game/APlayerHudPanel.cpp.
class APlayerHudPanel : public T2GUIElement {
public:
    // How the player is, by their health.
    enum {
        STATE_Happy,
        STATE_Hurt1,
        STATE_Hurt2,
        STATE_Hurt3,
        STATE_Dead
    };

    APlayerHudPanel();
    virtual ~APlayerHudPanel();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Init();
    void UpdateLayout();
    void ShowState(TINT a_iState);
    TINT GetState();
    // The player's character, or -1.
    TINT GetCharacter();
    void UpdateHealth();
    void UpdateNumber();
    void ResetFades();
    void InitText();
    void SetBackPicture(const TCHAR *a_szPicture);
    void SetHighlighted(TBOOL a_bHighlighted);
    TBOOL IsHealthLow();

    AGUIPolygon m_oFace;         // 0x54
    AGUIPolygon m_oBack;         // 0x1B0: behind it
    AGUIText m_oText;         // 0x30C: for a dead player
    TUINT8 m_aUnk480[0x40];
    AGUIAnimatedPicture m_oDead;         // 0x4C0: the picture of one
    TINT m_iCharacter;            // 0x5C0
    APlayer *m_pPlayer; // 0x5C4
    TINT m_iHealth;               // 0x5C8
    TINT m_iNumber;               // 0x5CC
    TBOOL m_bHurt;                // 0x5D0: was hit just now
    TBOOL m_bHealthLow;           // 0x5D4
    APlayerHudCounter m_oNumber;       // 0x5D8
};

#endif
