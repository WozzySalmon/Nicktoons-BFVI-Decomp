#ifndef GAME_TUNK80135224_H
#define GAME_TUNK80135224_H

#include "game/TUnkSingletonBase.h"
#include "game/GUIStyles.h"
#include "toshi/TVector2.h"

class AMatLibLoaderJob;
class ATextureLibrary;
class TTRB;
class TUnk7F0748AC;
class TUnk7F18BD34;

// The text styles the menu screens pass with each text (at +0x58 of the
// object at lbl_80135224). What each style is for is only known from use:
// 0x34 and 0x4C go with titles, 0x374 and 0x10C with the entries.
struct TUnk80135224Data {
    TUINT8 m_aUnk00[0x4];
    // How long a text takes to read: m_fTime for each m_fUnit characters.
    struct ReadTime {
        TFLOAT m_fUnit; // 0x0
        TFLOAT m_fTime; // 0x4
    };

    TUnk7F071B74Style m_oUnk04;       // 0x4: the style texts have at first
    TUnk7F071B74Style m_oUnk1C;       // 0x1C: a button in a prompt
    TUnk7F071B74Style m_oUnk34;       // 0x34
    TUnk7F071B74Style m_oUnk4C;       // 0x4C
    TUnk7F071B74Style m_oUnk64;       // 0x64: the text over a dead player
    TUnk7F071B74Style m_oUnk7C;       // 0x7C: the loading screen: the level's name,
    TUnk7F071B74Style m_oUnk94;       // 0x94: and the hint
    TUnk7F071B74Style m_oUnkAC;       // 0xAC
    TUnk7F071B74Style m_oUnkC4;       // 0xC4
    TUnk7F071B74Style m_oUnkDC;       // 0xDC: the times of a bonus level
    TUnk7F071B74Style m_oUnkF4;       // 0xF4
    TUnk7F0683D0Style m_oUnk10C;      // 0x10C: the text of a button
    TUnk7F0683D0Style m_oUnk148;      // 0x148: the text of a button of the AI network editor
    TUINT8 m_aUnk184[0x1E4 - 0x184];
    TUnk7F06A4D8Style m_oUnk1E4;      // 0x1E4
    TUnk7F06A4D8Style m_oUnk244;      // 0x244
    TUnk7F06A4D8Style m_oUnk2A4;      // 0x2A4
    TUINT8 m_aUnk304[0x33C - 0x304];
    TUnk7F06E174Style m_oUnk33C;      // 0x33C
    TUnk7F07347CStyle m_oUnk374;      // 0x374: the frame of a menu
    TUnk7F07347CStyle m_oUnk3EC;      // 0x3EC: a button's frame
    TUnk7F07347CStyle m_oUnk464;      // 0x464
    TUnk7F07347CStyle m_oUnk4DC;      // 0x4DC: the frame of a cheat's name
    TFLOAT m_fUnk554;                // 0x554: a frame less wide than this uses the small pictures
    TUnk7F071360Style m_oUnk558;      // 0x558
    TUnk7F071360Style m_oUnk56C;      // 0x56C
    TUnk7F06B4D4Style m_oUnk580;      // 0x580
    TUnk7F06B4D4Style m_oUnk590;      // 0x590
    TUINT8 m_aUnk5A0[0x5B0 - 0x5A0];
    TUnk7F06B4D4Style m_oUnk5B0;      // 0x5B0
    TUnk7F06EA74Style m_oUnk5C0;      // 0x5C0
    TFLOAT m_fUnk5C8;                 // 0x5C8: a menu's animation when it opens: of the shorter side
    TFLOAT m_fUnk5CC;                 // 0x5CC
    TFLOAT m_fUnk5D0;                 // 0x5D0
    TFLOAT m_fUnk5D4;                 // 0x5D4
    TFLOAT m_fUnk5D8;                 // 0x5D8: and of the longer one
    TFLOAT m_fUnk5DC;                 // 0x5DC
    TFLOAT m_fUnk5E0;                 // 0x5E0
    TFLOAT m_fUnk5E4;                 // 0x5E4
    TFLOAT m_fUnk5E8;          // 0x5E8: the animation of a chosen text button
    TFLOAT m_fUnk5EC;          // 0x5EC
    TFLOAT m_fUnk5F0;          // 0x5F0
    const TCHAR *m_aszUnk5F4[4]; // 0x5F4: the pictures of its underline,
    TFLOAT m_fUnk604;          // 0x604: how long each is shown,
    TFLOAT m_fUnk608;          // 0x608: how far below the text it is
    TFLOAT m_fUnk60C;          // 0x60C: and its height
    TUINT8 m_aUnk610[0x614 - 0x610];
    TFLOAT m_afUnk614[3];      // 0x614: a save slot: its colours: one that can be chosen,
    TFLOAT m_afUnk620[3];      // 0x620: one that can't,
    TFLOAT m_afUnk62C[3];      // 0x62C: and the selected one
    TFLOAT m_fUnk638;          // 0x638: the width of its texts,
    TFLOAT m_fUnk63C;          // 0x63C: the gaps between its parts
    TFLOAT m_fUnk640;          // 0x640
    TFLOAT m_fUnk644;          // 0x644
    TFLOAT m_fUnk648;          // 0x648: between the lines
    TFLOAT m_fUnk64C;          // 0x64C: and its margins
    TFLOAT m_fUnk650;          // 0x650
    TFLOAT m_fUnk654;          // 0x654: the scale of its number,
    TFLOAT m_fUnk658;          // 0x658: of its texts,
    TFLOAT m_fUnk65C;          // 0x65C: of its picture
    TFLOAT m_fUnk660;          // 0x660: and of the cursor
    const TCHAR *m_aszUnk664[3]; // 0x664: the cursor's pictures
    TFLOAT m_fUnk670;          // 0x670: how long each is shown
    const TCHAR *m_aszUnk674[10]; // 0x674: the levels' pictures
    const TCHAR *m_szUnk69C;   // 0x69C: an empty slot
    const TCHAR *m_szUnk6A0;   // 0x6A0
    const TCHAR *m_aszUnk6A4[3]; // 0x6A4: more levels' pictures
    TFLOAT m_fUnk6B0;          // 0x6B0: the height of a value with two texts
    TVector2 m_vUnk6B4;        // 0x6B4: the cheat screen: where its title is,
    TVector2 m_vUnk6BC;        // 0x6BC: its keys,
    TVector2 m_vUnk6C4;        // 0x6C4: its box
    TVector2 m_vUnk6CC;        // 0x6CC: and the code,
    TVector2 m_vUnk6D4;        // 0x6D4: the size of the box
    TVector2 m_vUnk6DC;        // 0x6DC: and of a key,
    TFLOAT m_fUnk6E4;          // 0x6E4: the gaps between the keys
    TFLOAT m_fUnk6E8;          // 0x6E8
    TUINT8 m_aUnk6EC[0x6FC - 0x6EC];
    TFLOAT m_fUnk6FC;          // 0x6FC: and between the digits of the code,
    TVector2 m_vUnk700;        // 0x700: where the digits are,
    TVector2 m_vUnk708;        // 0x708: and the lines under them,
    TVector2 m_vUnk710;        // 0x710: the size of the box with the cheat's name,
    TVector2 m_vUnk718;        // 0x718: where it is
    TFLOAT m_fUnk720;          // 0x720: and the name's width,
    TVector2 m_avUnk724[5];    // 0x724: where the button prompts are,
    TFLOAT m_fUnk74C;          // 0x74C: and the scales of the digits
    TFLOAT m_fUnk750;          // 0x750: and of the prompts
    TFLOAT m_fUnk754;          // 0x754: how fast an element turns round
    TFLOAT m_fUnk758;          // 0x758
    TBOOL m_bUnk75C;           // 0x75C: the other way round
    TFLOAT m_fUnk760;          // 0x760: how long a menu stays closed,
    TFLOAT m_fUnk764;          // 0x764: and open
    TUINT8 m_aUnk768[0x770 - 0x768];
    TFLOAT m_fUnk770;          // 0x770: the loading screen: the level's name and
    TFLOAT m_fUnk774;          // 0x774: the hint, from the bottom
    TFLOAT m_fUnk778;          // 0x778: the trophy viewer: the alpha of a trophy that isn't selected
    TFLOAT m_fUnk77C;          // 0x77C: and its scale,
    TFLOAT m_fUnk780;          // 0x780: and the scale of the selected one
    // Where a trophy is and its angle.
    struct TUnk784 {
        TVector2 m_vPosition; // 0x0
        TFLOAT m_fAngle;      // 0x8
    };
    TUnk784 m_aUnk784[8];      // 0x784: the bonus levels'
    TUnk784 m_aUnk7E4[6];      // 0x7E4: and the costumes'
    TVector2 m_vUnk82C;        // 0x82C: where the text about a trophy is
    TFLOAT m_fUnk834;          // 0x834: the scale of a number in it,
    TFLOAT m_fUnk838;          // 0x838: the gap between its parts,
    TFLOAT m_fUnk83C;          // 0x83C: its height,
    TFLOAT m_fUnk840;          // 0x840: the scale of a time in it
    TFLOAT m_fUnk844;          // 0x844: and of all of it
    TUINT8 m_aUnk848[4];
    TFLOAT m_fUnk84C;          // 0x84C: and of a picture in it
    TFLOAT m_fUnk850;          // 0x850: the largest angle of a medal
    TUINT8 m_aUnk854[0x864 - 0x854];
    TFLOAT m_fUnk864;          // 0x864: the scale of a level's pictures
    TFLOAT m_fUnk868;          // 0x868: and their distance from the bottom
    TFLOAT m_fUnk86C;          // 0x86C: the pause menu: the pictures' distance from the sides,
    TFLOAT m_fUnk870;          // 0x870: and the text's from the top
    TFLOAT m_fUnk874;          // 0x874: the gap between its elements,
    TFLOAT m_fUnk878;          // 0x878: and the fades of two of them
    TFLOAT m_fUnk87C;          // 0x87C
    TFLOAT m_fUnk880;          // 0x880: a player's name over a counter: the scale of their picture
    TFLOAT m_fUnk884;          // 0x884: and of the number of pickups,
    TFLOAT m_fUnk888;          // 0x888: the gap between them
    TFLOAT m_fUnk88C;          // 0x88C: and its width, a part of the screen's
    TFLOAT m_fUnk890;          // 0x890: how long the message about a costume's price stays
    TFLOAT m_fUnk894;          // 0x894
    TFLOAT m_fUnk898;          // 0x898: the end of a level: the size of its frame,
    TFLOAT m_fUnk89C;          // 0x89C
    TFLOAT m_fUnk8A0;          // 0x8A0: the gap below the title,
    TFLOAT m_fUnk8A4;          // 0x8A4: the size of a player's part
    TFLOAT m_fUnk8A8;          // 0x8A8
    TFLOAT m_fUnk8AC;          // 0x8AC: and its position,
    TFLOAT m_fUnk8B0;          // 0x8B0
    TFLOAT m_fUnk8B4;          // 0x8B4: how far the face is from that,
    TINT m_iUnk8B8;            // 0x8B8: the colour behind it,
    TINT m_iUnk8BC;            // 0x8BC
    TINT m_iUnk8C0;            // 0x8C0
    TFLOAT m_fUnk8C4;          // 0x8C4: and the gaps between what is found
    TFLOAT m_fUnk8C8;          // 0x8C8
    TFLOAT m_fUnk8CC;          // 0x8CC: the countdown: how long its number fades,
    TFLOAT m_fUnk8D0;          // 0x8D0: how long it changes its size,
    TFLOAT m_fUnk8D4;          // 0x8D4: its largest size,
    TFLOAT m_fUnk8D8;          // 0x8D8: and the one it stops at
    TVector2 m_vUnk8DC;        // 0x8DC: where the bonus timer is, from the player's corner
    TFLOAT m_fUnk8E4;          // 0x8E4
    TFLOAT m_fUnk8E8;          // 0x8E8: the scale of a time's last part
    TFLOAT m_fUnk8EC;          // 0x8EC: and the gap before it
    TVector2 m_avUnk8F0[7];    // 0x8F0: where the parts of the bonus levels' result
    TUINT8 m_aUnk928[0x4];     // screens go
    TFLOAT m_fUnk92C;          // 0x92C: the animation of a won round
    TFLOAT m_fUnk930;          // 0x930
    TFLOAT m_fUnk934;          // 0x934
    TFLOAT m_fUnk938;          // 0x938: the size of the result screens' box
    TFLOAT m_fUnk93C;          // 0x93C
    TVector2 m_avUnk940[4];    // 0x940
    const TCHAR *m_szUnk960;   // 0x960: the picture of a round that is won
    const TCHAR *m_szUnk964;   // 0x964: and of one that isn't
    TFLOAT m_fUnk968;          // 0x968: where it goes with one player
    TFLOAT m_fUnk96C;          // 0x96C
    TFLOAT m_fUnk970;          // 0x970: the bonus timer's text scale
    TVector2 m_vUnk974;        // 0x974: where it is,
    TFLOAT m_afUnk97C[3];      // 0x97C: its colour,
    TFLOAT m_afUnk988[3];      // 0x988: and the other one when there is little time left
    TVector2 m_avUnk994[2];    // 0x994: where the times of a bonus level are,
    const TCHAR *m_szUnk9A4;   // 0x9A4: the picture behind them
    TFLOAT m_fUnk9A8;          // 0x9A8: and their scales
    TFLOAT m_fUnk9AC;          // 0x9AC
    TVector2 m_vUnk9B0;        // 0x9B0: where they all are
    TFLOAT m_afUnk9B8[3];      // 0x9B8: the picture's colour
    TFLOAT m_fUnk9C4;          // 0x9C4: the autosave text's distance from the right,
    TFLOAT m_fUnk9C8;          // 0x9C8: from the bottom,
    TFLOAT m_fUnk9CC;          // 0x9CC: and from the bottom over the HUD
    ReadTime m_aReadTimes[7];  // 0x9D0: for each of the console's languages
    TFLOAT m_fUnkA08;          // 0xA08
    TFLOAT m_fUnkA0C;          // 0xA0C
};

// The GUI's manager (0x60 bytes): the texture libraries of the GUI, the text
// styles and the element all screens are in. Code in game/Unk7F067140.cpp.
class TUnk80135224 : public TUnkSingletonBase<TUnk80135224> {
public:
    enum {
        NUM_LIBRARIES = 6
    };

    // Loads a library in the background.
    struct Job {
        TBOOL m_bLoading;          // 0x0
        AMatLibLoaderJob *m_pJob; // 0x4
    };

    TUnk80135224();
    virtual ~TUnk80135224();

    void LoadTRB();
    void UnloadTRB();
    // Takes the libraries that have been loaded.
    void Update(TFLOAT a_fDeltaTime);
    void LoadLibrary(TINT a_iLibrary);
    void UnloadLibrary(TINT a_iLibrary);
    void CreateRootElement();
    // The element the screens are added to.
    TUnk7F18BD34 *GetRootElement();
    // The lines around the viewports.
    void ShowViewportLines(TBOOL a_bShow);

    static TUnk80135224 *ms_pSingleton __asm__("lbl_80135224");

    ATextureLibrary *m_apLibraries[NUM_LIBRARIES]; // 0x4
    Job m_aJobs[NUM_LIBRARIES];                    // 0x1C
    TUnk7F0748AC *m_pViewportLines;                // 0x4C
    TUnk7F18BD34 *m_pRootElement;                  // 0x50
    TTRB *m_pTRB;                                  // 0x54
    TUnk80135224Data *m_pUnk58;                    // 0x58
};

#endif
