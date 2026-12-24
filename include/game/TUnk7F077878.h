#ifndef GAME_TUNK7F077878_H
#define GAME_TUNK7F077878_H

#include "game/TUnk7F0676F4.h"
#include "game/TUnk7F0694B0.h"
#include "game/TUnk7F069CF4.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F076BCC.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/T2Array.h"
#include "toshi/TVector2.h"

class TTRB;
class TUnk7F10E30CEntry;

// The data of the players' display, from data/gui/playerhuddata.trb.
struct TUnk7F077878Data {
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
        TFLOAT m_fUnk08;
        TFLOAT m_fUnk0C;
    };

    TUINT8 m_aUnk00[0x10];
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
    TUINT8 m_aUnk1B4[0x40];
    TFLOAT m_fJoinFadeIn;            // 0x1F4: the times of the text for another player
    TFLOAT m_fJoinShown;             // 0x1F8
    TFLOAT m_fJoinFadeOut;           // 0x1FC
};

// The players' display (0x3808 bytes), kept in lbl_8013524C. Code in
// game/Unk7F077878.cpp.
class TUnk7F077878 : public T2GUIElement, public TUnkSingletonBase<TUnk7F077878> {
public:
    enum {
        NUM_PANELS = 2
    };

    enum {
        FLASH_Hurt,
        FLASH_HealthLow,
        NUM_FLASHES
    };

    TUnk7F077878();
    virtual ~TUnk7F077878();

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
    TINT GetPanel(TUnk7F10E30CEntry *a_pPlayer);
    void Update(TFLOAT a_fDeltaTime);
    void UpdatePanels();
    // The anchors in a panel, and of the panel.
    TINT GetContentAnchor(TINT a_iPanel);
    TINT GetPanelAnchor(TINT a_iPanel);
    TUnk7F0676F4 GetFaceScaling();
    void Unk7F0782AC();
    const TCHAR *GetBackPicture();
    const TCHAR *GetHighlightedPicture();
    void SetHighlighted(TBOOL a_bHighlighted);
    void InitFlashes();
    void AddFlash(T2GUIElement *a_pElement, TINT a_iFlash);
    void RemoveFlash(T2GUIElement *a_pElement, TINT a_iFlash);

    static TUnk7F077878 *ms_pSingleton __asm__("lbl_8013524C");

    TTRB *m_pTRB;                                // 0x58
    TUnk7F077878Data *m_pData;                   // 0x5C
    T2Array<TUnk7F076BCC, NUM_PANELS> m_aPanels; // 0x60
    TINT m_iNumPlayers;                          // 0x2280
    T2Array<TUnk7F069CF4, NUM_FLASHES> m_aFlashes; // 0x2284
    TUnk7F0694B0 m_oPrompts;                     // 0x2384
    TUnk7F071B74 m_oJoin;                        // 0x3690: the text for another player
    TFLOAT m_fJoinTime;                          // 0x3804
};

extern TUnk7F077878 *lbl_8013524C __asm__("lbl_8013524C");

#endif
