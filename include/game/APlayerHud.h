#ifndef GAME_APLAYERHUD_H
#define GAME_APLAYERHUD_H

#include "game/AAnimatedValueSettings.h"
#include "game/AButtonPromptBar.h"
#include "game/AGUIColourAnimation.h"
#include "game/AGUIText.h"
#include "game/APlayerHudPanel.h"
#include "toshi/TStaticSingleton.h"
#include "toshi/T2Array.h"
#include "toshi/TVector2.h"

class TTRB;
class APlayer;

// The data of the players' display, from data/gui/playerhuddata.trb.
struct APlayerHudData {
    struct Colour {
        TFLOAT r;
        TFLOAT g;
        TFLOAT b;
    };

    // Two colours that something changes between.
    struct Flash {
        Colour m_oFrom;
        Colour m_oTo;
        TFLOAT m_fTime;
    };

    // How something grows.
    struct Scaling {
        TFLOAT m_fScale;
        TFLOAT m_fTime;
        TFLOAT m_fMin;
        TFLOAT m_fMax;
    };

    const TCHAR *m_szName;           // 0x0: "PlayerHUD"; not read
    TFLOAT m_afUnused04[3];          // 0x4: 3, 5, 0.3
    TINT m_aiHealths[3];             // 0x10: at least this for each state of a player
    const TCHAR *m_aszFaces[8 * 4];  // 0x1C: of each character in each of four states
    TFLOAT m_fMargin;                // 0x9C: around the display
    const TCHAR *m_aszPictures[6];   // 0xA0: of what a player has left,
    TVector2 m_avPositions[6];       // 0xB8: where they are,
    Scaling m_oPictureScaling;       // 0xE8: and how they grow
    const TCHAR *m_szExtra1;         // 0xF8: two more pictures,
    const TCHAR *m_szExtra2;         // 0xFC
    TVector2 m_vExtra1;              // 0x100: their positions
    TVector2 m_vExtra2;              // 0x108
    TFLOAT m_fExtra1Scale;           // 0x110: and scales
    TFLOAT m_fExtra2Scale;           // 0x114
    const TCHAR *m_aszDead[3];       // 0x118: shown one after the other
    const TCHAR *m_szBack;           // 0x124: behind a face,
    const TCHAR *m_szHighlighted;    // 0x128: and when it is highlighted
    Scaling m_oFaceScaling;          // 0x12C
    TFLOAT m_fDeadDelay;             // 0x13C: how long each of m_aszDead is shown
    TFLOAT m_afColours[5 * 3];       // 0x140: of the player's state: red, green, blue
    Flash m_aFlashes[2];             // 0x17C
    // The display of the Ripped Zipper's ammunition, which this game doesn't
    // have any more. Not read.
    TFLOAT m_afUnused1B4[3];         // 0x1B4: 0, 0, 0
    TFLOAT m_fUnused1C0;             // 0x1C0: 40
    const TCHAR *m_szZipperJar;        // 0x1C4: "RZJar"
    const TCHAR *m_szZipperAmmo;       // 0x1C8: "RZAmmo"
    const TCHAR *m_szZipperBackground; // 0x1CC: "RZBackground"
    TFLOAT m_afUnused1D0[9];         // 0x1D0: 0, 0, 0, 1, 0, 1.4, 0, 1, 0.25
    TFLOAT m_fJoinFadeIn;            // 0x1F4: the times of the text for another player
    TFLOAT m_fJoinShown;             // 0x1F8
    TFLOAT m_fJoinFadeOut;           // 0x1FC
};

// The players' display (0x3808 bytes), kept in APlayerHud::ms_pSingleton. Code in
// game/APlayerHud.cpp.
class APlayerHud : public T2GUIElement, public TStaticSingleton<APlayerHud> {
public:
    enum {
        NUM_PANELS = 2
    };

    enum {
        FLASH_Hurt,
        FLASH_HealthLow,
        NUM_FLASHES
    };

    APlayerHud();
    virtual ~APlayerHud();

    void LoadTRB();
    void UnloadTRB();
    // The colour of a player's state.
    TUINT32 GetColour(TINT a_iState);
    // A character's face.
    const TCHAR *GetFacePicture(TINT a_iCharacter, TINT a_iState);
    // The pictures for a dead player, 1 to 3.
    const TCHAR *GetDeadPicture(TINT a_iIndex);
    TFLOAT GetDeadDelay();
    void Show();
    // Gives the panels their players.
    void UpdatePlayers();
    // Which panel a player has.
    TINT GetPanel(APlayer *a_pPlayer);
    void Update(TFLOAT a_fDeltaTime);
    void UpdatePanels();
    // The anchors in a panel, and of the panel.
    TINT GetContentAnchor(TINT a_iPanel);
    TINT GetPanelAnchor(TINT a_iPanel);
    AAnimatedValueSettings GetFaceScaling();
    void Unk7F0782AC();
    const TCHAR *GetBackPicture();
    const TCHAR *GetHighlightedPicture();
    void SetHighlighted(TBOOL a_bHighlighted);
    void InitFlashes();
    void AddFlash(T2GUIElement *a_pElement, TINT a_iFlash);
    void RemoveFlash(T2GUIElement *a_pElement, TINT a_iFlash);

    static APlayerHud *ms_pSingleton;

    TTRB *m_pTRB;                                // 0x58
    APlayerHudData *m_pData;                   // 0x5C
    T2Array<APlayerHudPanel, NUM_PANELS> m_aPanels; // 0x60
    TINT m_iNumPlayers;                          // 0x2280
    T2Array<AGUIColourAnimation, NUM_FLASHES> m_aFlashes; // 0x2284
    AButtonPromptBar m_oPrompts;                     // 0x2384
    AGUIText m_oJoin;                        // 0x3690: the text for another player
    TFLOAT m_fJoinTime;                          // 0x3804
};


#endif
