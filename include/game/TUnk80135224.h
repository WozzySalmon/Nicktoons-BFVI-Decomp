#ifndef GAME_TUNK80135224_H
#define GAME_TUNK80135224_H

#include "game/TUnkSingletonBase.h"
#include "game/TUnk7F0683D0.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F07347C.h"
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
    TUnk7F071B74Style m_oUnk04;       // 0x4: the style texts have at first
    TUnk7F071B74Style m_oUnk1C;       // 0x1C: a button in a prompt
    TUnk7F071B74Style m_oUnk34;       // 0x34
    TUINT8 m_aUnk4C[0xAC - 0x4C];
    TUnk7F071B74Style m_oUnkAC;       // 0xAC
    TUINT8 m_aUnkC4[0x10C - 0xC4];
    TUnk7F0683D0Style m_oUnk10C;      // 0x10C: the text of a button
    TUnk7F0683D0Style m_oUnk148;      // 0x148: the text of a button of the AI network editor
    TUINT8 m_aUnk184[0x1E4 - 0x184];
    TUINT8 m_aUnk1E4[0x244 - 0x1E4];
    TUINT8 m_aUnk244[0x2A4 - 0x244];
    TUINT8 m_aUnk2A4[0x33C - 0x2A4];
    TUINT8 m_aUnk33C[0x374 - 0x33C];
    TUnk7F07347CStyle m_oUnk374;      // 0x374: the frame of a menu
    TUnk7F07347CStyle m_oUnk3EC;      // 0x3EC: a button's frame
    TUINT8 m_aUnk464[0x554 - 0x464];
    TFLOAT m_fUnk554;                // 0x554: a frame less wide than this uses the small pictures
    TUINT8 m_aUnk558[0x56C - 0x558];
    TUINT8 m_aUnk56C[0x580 - 0x56C];
    TUINT8 m_aUnk580[0x590 - 0x580];
    TUINT8 m_aUnk590[0x5B0 - 0x590];
    struct TUnk5B0 {
        TUINT8 m_aUnk00[0x4];
        TFLOAT m_fUnk04;
        TUINT8 m_aUnk08[0x4];
        TFLOAT m_fUnk0C;
    } m_oUnk5B0;               // 0x5B0
    TUINT8 m_aUnk5C0[0x5E8 - 0x5C0];
    TFLOAT m_fUnk5E8;          // 0x5E8: the animation of a chosen text button
    TFLOAT m_fUnk5EC;          // 0x5EC
    TFLOAT m_fUnk5F0;          // 0x5F0
    const TCHAR *m_aszUnk5F4[4]; // 0x5F4: the pictures of its underline,
    TFLOAT m_fUnk604;          // 0x604: how long each is shown,
    TFLOAT m_fUnk608;          // 0x608: how far below the text it is
    TFLOAT m_fUnk60C;          // 0x60C: and its height
    TUINT8 m_aUnk610[0x874 - 0x610];
    TFLOAT m_fUnk874;          // 0x874: the pause menu: the gap between its elements,
    TFLOAT m_fUnk878;          // 0x878: and the fades of two of them
    TFLOAT m_fUnk87C;          // 0x87C
    TUINT8 m_aUnk880[0x894 - 0x880];
    TFLOAT m_fUnk894;          // 0x894
    TUINT8 m_aUnk898[0x8CC - 0x898];
    TFLOAT m_fUnk8CC;          // 0x8CC: the countdown: how long its number fades,
    TFLOAT m_fUnk8D0;          // 0x8D0: how long it changes its size,
    TFLOAT m_fUnk8D4;          // 0x8D4: its largest size,
    TFLOAT m_fUnk8D8;          // 0x8D8: and the one it stops at
    TUINT8 m_aUnk8DC[0x8E4 - 0x8DC];
    TFLOAT m_fUnk8E4;          // 0x8E4
    TUINT8 m_aUnk8E8[0x8];
    TVector2 m_avUnk8F0[7];    // 0x8F0: where the parts of the bonus levels' result
    TUINT8 m_aUnk928[0x10];    // screens go
    TFLOAT m_fUnk938;          // 0x938: the size of the result screens' box
    TFLOAT m_fUnk93C;          // 0x93C
    TVector2 m_avUnk940[4];    // 0x940
    TUINT8 m_aUnk960[0x8];
    TFLOAT m_fUnk968;          // 0x968: where it goes with one player
    TFLOAT m_fUnk96C;          // 0x96C
    TFLOAT m_fUnk970;          // 0x970: the bonus timer's text scale
    TUINT8 m_aUnk974[0x9C4 - 0x974];
    TFLOAT m_fUnk9C4;          // 0x9C4: the autosave text's distance from the right,
    TFLOAT m_fUnk9C8;          // 0x9C8: from the bottom,
    TFLOAT m_fUnk9CC;          // 0x9CC: and from the bottom over the HUD
    TUINT8 m_aUnk9D0[0xA08 - 0x9D0];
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
