#ifndef GAME_AGUIMANAGER_H
#define GAME_AGUIMANAGER_H

#include "toshi/TStaticSingleton.h"
#include "game/GUIStyles.h"
#include "toshi/TVector2.h"

class AMatLibLoaderJob;
class ATextureLibrary;
class TTRB;
class AViewportBorders;
class T2GUIElement;

// The text styles the menu screens pass with each text (at +0x58 of the
// object at AGUIManager::ms_pSingleton). What each style is for is only known from use:
// 0x34 and 0x4C go with titles, 0x374 and 0x10C with the entries.
struct AGUIManagerData {
    const TCHAR *m_szName; // 0x0: "GUIManager"; not read
    // How long a text takes to read: m_fTime for each m_fUnit characters.
    struct ReadTime {
        TFLOAT m_fUnit; // 0x0
        TFLOAT m_fTime; // 0x4
    };

    AGUITextStyle m_oDefaultText;       // 0x4: the style texts have at first
    AGUITextStyle m_oPromptButtonText;       // 0x1C: a button in a prompt
    AGUITextStyle m_oTitleText;       // 0x34
    AGUITextStyle m_oMessageText;       // 0x4C
    AGUITextStyle m_oDeadPlayerText;       // 0x64: the text over a dead player
    AGUITextStyle m_oLevelNameText;       // 0x7C: the loading screen: the level's name,
    AGUITextStyle m_oHintText;       // 0x94: and the hint
    AGUITextStyle m_oPromptText;       // 0xAC
    AGUITextStyle m_oTimeText;       // 0xC4
    AGUITextStyle m_oBonusTimeText;       // 0xDC: the times of a bonus level
    AGUITextStyle m_oTimeToBeatText;       // 0xF4
    AGUIButtonStyle m_oButtonText;      // 0x10C: the text of a button
    AGUIButtonStyle m_oEditorButtonText;      // 0x148: the text of a button of the AI network editor
    AGUIValueListStyle m_oUnusedValues;      // 0x184: not read; its values are like those of the next
    AGUIValueListStyle m_oChoiceValues;      // 0x1E4
    AGUIValueListStyle m_oCheatValues;      // 0x244
    AGUIValueListStyle m_oCutsceneList;      // 0x2A4
    AGUIValueStyle m_oUnusedValue;      // 0x304: not read
    AGUIMenuEntryStyle m_oChoiceEntry;      // 0x33C
    AGUIFrameStyle m_oMenuFrame;      // 0x374: the frame of a menu
    AGUIFrameStyle m_oButtonFrame;      // 0x3EC: a button's frame
    AGUIFrameStyle m_oMessageFrame;      // 0x464
    AGUIFrameStyle m_oCheatNameFrame;      // 0x4DC: the frame of a cheat's name
    TFLOAT m_fSmallFrameWidth;                // 0x554: a frame less wide than this uses the small pictures
    AGUISliderStyle m_oDefaultSlider;      // 0x558
    AGUISliderStyle m_oVolumeSlider;      // 0x56C
    AGUIMenuStyle m_oMenuStyle;      // 0x580
    AGUIMenuStyle m_oControllerHelpMenu;      // 0x590
    AGUIMenuStyle m_oUnusedMenu;      // 0x5A0: all 0, not read
    AGUIMenuStyle m_oBonusLevelMenu;      // 0x5B0
    AGUIMenuSliderStyle m_oVolumeSliderEntry;      // 0x5C0
    TFLOAT m_fMenuOpenShort;                 // 0x5C8: a menu's animation when it opens: of the shorter side
    TFLOAT m_fMenuOpenShortMin;                 // 0x5CC
    TFLOAT m_fMenuOpenShortEnd;                 // 0x5D0
    TFLOAT m_fMenuOpenShortPeriod;                 // 0x5D4
    TFLOAT m_fMenuOpenLong;                 // 0x5D8: and of the longer one
    TFLOAT m_fMenuOpenLongMin;                 // 0x5DC
    TFLOAT m_fMenuOpenLongEnd;                 // 0x5E0
    TFLOAT m_fMenuOpenLongPeriod;                 // 0x5E4
    TFLOAT m_fSelectAnimation;          // 0x5E8: the animation of a chosen text button
    TFLOAT m_fSelectMin;          // 0x5EC
    TFLOAT m_fSelectPeriod;          // 0x5F0
    const TCHAR *m_aszUnderline[4]; // 0x5F4: the pictures of its underline,
    TFLOAT m_fUnderlineDelay;          // 0x604: how long each is shown,
    TFLOAT m_fUnderlineOffset;          // 0x608: how far below the text it is
    TFLOAT m_fUnderlineHeight;          // 0x60C: and its height
    TINT m_iSlotFont;              // 0x610: 0, not read; every style has its font before the colours
    TFLOAT m_afSlotColour[3];      // 0x614: a save slot: its colours: one that can be chosen,
    TFLOAT m_afSlotDisabledColour[3];      // 0x620: one that can't,
    TFLOAT m_afSlotSelectedColour[3];      // 0x62C: and the selected one
    TFLOAT m_fSlotTextWidth;          // 0x638: the width of its texts,
    TFLOAT m_fSlotGap;          // 0x63C: the gaps between its parts
    TFLOAT m_fSlotNumberGap;          // 0x640
    TFLOAT m_fSlotTextGap;          // 0x644
    TFLOAT m_fSlotLineGap;          // 0x648: between the lines
    TFLOAT m_fSlotMargin;          // 0x64C: and its margins
    TFLOAT m_fSlotMarginY;          // 0x650
    TFLOAT m_fSlotNumberScale;          // 0x654: the scale of its number,
    TFLOAT m_fSlotTextScale;          // 0x658: of its texts,
    TFLOAT m_fSlotPictureScale;          // 0x65C: of its picture
    TFLOAT m_fSlotCursorScale;          // 0x660: and of the cursor
    const TCHAR *m_aszCursor[3]; // 0x664: the cursor's pictures
    TFLOAT m_fCursorDelay;          // 0x670: how long each is shown
    const TCHAR *m_aszLevelPictures[10]; // 0x674: the levels' pictures
    const TCHAR *m_szEmptySlotPicture;   // 0x69C: an empty slot
    const TCHAR *m_szNoGamePicture;   // 0x6A0
    const TCHAR *m_aszMoreLevelPictures[3]; // 0x6A4: more levels' pictures
    TFLOAT m_fDoubleTextHeight;          // 0x6B0: the height of a value with two texts
    TVector2 m_vCheatTitle;        // 0x6B4: the cheat screen: where its title is,
    TVector2 m_vCheatKeys;        // 0x6BC: its keys,
    TVector2 m_vCheatBox;        // 0x6C4: its box
    TVector2 m_vCheatCode;        // 0x6CC: and the code,
    TVector2 m_vCheatBoxSize;        // 0x6D4: the size of the box
    TVector2 m_vCheatKeySize;        // 0x6DC: and of a key,
    TFLOAT m_fCheatKeyGap;          // 0x6E4: the gaps between the keys
    TFLOAT m_fCheatKeyColumnGap;          // 0x6E8
    TFLOAT m_afUnused6EC[4];          // 0x6EC: 0, 1, 0, 1
    TFLOAT m_fCheatDigitGap;          // 0x6FC: and between the digits of the code,
    TVector2 m_vCheatDigits;        // 0x700: where the digits are,
    TVector2 m_vCheatLines;        // 0x708: and the lines under them,
    TVector2 m_vCheatNameSize;        // 0x710: the size of the box with the cheat's name,
    TVector2 m_vCheatName;        // 0x718: where it is
    TFLOAT m_fCheatNameWidth;          // 0x720: and the name's width,
    TVector2 m_avCheatPrompts[5];    // 0x724: where the button prompts are,
    TFLOAT m_fCheatDigitScale;          // 0x74C: and the scales of the digits
    TFLOAT m_fCheatPromptScale;          // 0x750: and of the prompts
    TFLOAT m_fRotateSpeed;          // 0x754: how fast an element turns round
    TFLOAT m_fRotateUnused758;          // 0x758
    TBOOL m_bRotateBackwards;           // 0x75C: the other way round
    TFLOAT m_fMenuClosedTime;          // 0x760: how long a menu stays closed,
    TFLOAT m_fMenuOpenTime;          // 0x764: and open
    TFLOAT m_afUnused768[2];          // 0x768: -10, 20
    TFLOAT m_fLoadingNameBottom;          // 0x770: the loading screen: the level's name and
    TFLOAT m_fLoadingHintBottom;          // 0x774: the hint, from the bottom
    TFLOAT m_fTrophyAlpha;          // 0x778: the trophy viewer: the alpha of a trophy that isn't selected
    TFLOAT m_fTrophyScale;          // 0x77C: and its scale,
    TFLOAT m_fTrophySelectedScale;          // 0x780: and the scale of the selected one
    // Where a trophy is and its angle.
    struct ATrophyPlace {
        TVector2 m_vPosition; // 0x0
        TFLOAT m_fAngle;      // 0x8
    };
    ATrophyPlace m_aBonusTrophies[8];      // 0x784: the bonus levels'
    ATrophyPlace m_aCostumeTrophies[6];      // 0x7E4: and the costumes'
    TVector2 m_vTrophyText;        // 0x82C: where the text about a trophy is
    TFLOAT m_fTrophyNumberScale;          // 0x834: the scale of a number in it,
    TFLOAT m_fTrophyTextGap;          // 0x838: the gap between its parts,
    TFLOAT m_fTrophyTextHeight;          // 0x83C: its height,
    TFLOAT m_fTrophyTimeScale;          // 0x840: the scale of a time in it
    TFLOAT m_fTrophyTextScale;          // 0x844: and of all of it
    TFLOAT m_fUnused848;          // 0x848: 0.3; a scale by its place
    TFLOAT m_fTrophyTextPictureScale;          // 0x84C: and of a picture in it
    TFLOAT m_fMedalAngle;          // 0x850: the largest angle of a medal
    TFLOAT m_afUnused854[4];          // 0x854: 1, 0.9, 0.8, 0.7
    TFLOAT m_fLevelPictureScale;          // 0x864: the scale of a level's pictures
    TFLOAT m_fLevelPictureBottom;          // 0x868: and their distance from the bottom
    TFLOAT m_fPausePictureSide;          // 0x86C: the pause menu: the pictures' distance from the sides,
    TFLOAT m_fPauseTextTop;          // 0x870: and the text's from the top
    TFLOAT m_fPauseGap;          // 0x874: the gap between its elements,
    TFLOAT m_fPauseFade;          // 0x878: and the fades of two of them
    TFLOAT m_fPauseFadePeriod;          // 0x87C
    TFLOAT m_fCounterPictureScale;          // 0x880: a player's name over a counter: the scale of their picture
    TFLOAT m_fCounterNumberScale;          // 0x884: and of the number of pickups,
    TFLOAT m_fCounterGap;          // 0x888: the gap between them
    TFLOAT m_fCounterWidth;          // 0x88C: and its width, a part of the screen's
    TFLOAT m_fCostMessageTime;          // 0x890: how long the message about a costume's price stays
    TFLOAT m_fDecorationMessageTime;          // 0x894
    TFLOAT m_fEndLevelFrameSize;          // 0x898: the end of a level: the size of its frame,
    TFLOAT m_fEndLevelFrameHeight;          // 0x89C
    TFLOAT m_fEndLevelTitleGap;          // 0x8A0: the gap below the title,
    TFLOAT m_fEndLevelPlayerSize;          // 0x8A4: the size of a player's part
    TFLOAT m_fEndLevelPlayerHeight;          // 0x8A8
    TFLOAT m_fEndLevelPlayerPosition;          // 0x8AC: and its position,
    TFLOAT m_fEndLevelPlayerY;          // 0x8B0
    TFLOAT m_fEndLevelFaceOffset;          // 0x8B4: how far the face is from that,
    TINT m_iEndLevelFaceRed;            // 0x8B8: the colour behind it,
    TINT m_iEndLevelFaceGreen;            // 0x8BC
    TINT m_iEndLevelFaceBlue;            // 0x8C0
    TFLOAT m_fEndLevelFindGap;          // 0x8C4: and the gaps between what is found
    TFLOAT m_fEndLevelFindColumnGap;          // 0x8C8
    TFLOAT m_fCountdownFade;          // 0x8CC: the countdown: how long its number fades,
    TFLOAT m_fCountdownScaleTime;          // 0x8D0: how long it changes its size,
    TFLOAT m_fCountdownMaxScale;          // 0x8D4: its largest size,
    TFLOAT m_fCountdownEndScale;          // 0x8D8: and the one it stops at
    TVector2 m_vBonusTimer;        // 0x8DC: where the bonus timer is, from the player's corner
    TFLOAT m_fReadyPromptY;          // 0x8E4
    TFLOAT m_fTimeLastPartScale;          // 0x8E8: the scale of a time's last part
    TFLOAT m_fTimeLastPartGap;          // 0x8EC: and the gap before it
    TVector2 m_avBonusResultParts[7];    // 0x8F0: where the parts of the bonus levels' result
    TFLOAT m_fUnused928;          // screens go; 0x928: 3
    TFLOAT m_fRoundWonAnimation;          // 0x92C: the animation of a won round
    TFLOAT m_fRoundWonEndScale;          // 0x930
    TFLOAT m_fRoundWonPeriod;          // 0x934
    TFLOAT m_fBonusResultBoxSize;          // 0x938: the size of the result screens' box
    TFLOAT m_fBonusResultBoxHeight;          // 0x93C
    TVector2 m_avBonusResultPositions[4];    // 0x940
    const TCHAR *m_szRoundWonPicture;   // 0x960: the picture of a round that is won
    const TCHAR *m_szRoundLostPicture;   // 0x964: and of one that isn't
    TFLOAT m_fOnePlayerRounds;          // 0x968: where it goes with one player
    TFLOAT m_fOnePlayerRoundsY;          // 0x96C
    TFLOAT m_fBonusTimerScale;          // 0x970: the bonus timer's text scale
    TVector2 m_vBonusTimerText;        // 0x974: where it is,
    TFLOAT m_afBonusTimerColour[3];      // 0x97C: its colour,
    TFLOAT m_afBonusTimerLowColour[3];      // 0x988: and the other one when there is little time left
    TVector2 m_avBonusTimes[2];    // 0x994: where the times of a bonus level are,
    const TCHAR *m_szBonusTimesPicture;   // 0x9A4: the picture behind them
    TFLOAT m_fBonusTimesScale;          // 0x9A8: and their scales
    TFLOAT m_fTimeToBeatScale;          // 0x9AC
    TVector2 m_vBonusTimesPosition;        // 0x9B0: where they all are
    TFLOAT m_afBonusTimesColour[3];      // 0x9B8: the picture's colour
    TFLOAT m_fAutosaveRight;          // 0x9C4: the autosave text's distance from the right,
    TFLOAT m_fAutosaveBottom;          // 0x9C8: from the bottom,
    TFLOAT m_fAutosaveHudBottom;          // 0x9CC: and from the bottom over the HUD
    ReadTime m_aReadTimes[7];  // 0x9D0: for each of the console's languages
    TFLOAT m_fSplashTextX;          // 0xA08
    TFLOAT m_fSplashTextY;          // 0xA0C
};

// The GUI's manager (0x60 bytes): the texture libraries of the GUI, the text
// styles and the element all screens are in. Code in game/AGUIManager.cpp.
class AGUIManager : public TStaticSingleton<AGUIManager> {
public:
    enum {
        NUM_LIBRARIES = 6
    };

    // Loads a library in the background.
    struct Job {
        TBOOL m_bLoading;          // 0x0
        AMatLibLoaderJob *m_pJob; // 0x4
    };

    AGUIManager();
    virtual ~AGUIManager();

    void LoadTRB();
    void UnloadTRB();
    // Takes the libraries that have been loaded.
    void Update(TFLOAT a_fDeltaTime);
    void LoadLibrary(TINT a_iLibrary);
    void UnloadLibrary(TINT a_iLibrary);
    void CreateSafeArea();
    // The element the screens are added to.
    T2GUIElement *GetSafeArea();
    // The lines around the viewports.
    void ShowViewportLines(TBOOL a_bShow);

    static AGUIManager *ms_pSingleton;

    ATextureLibrary *m_apLibraries[NUM_LIBRARIES]; // 0x4
    Job m_aJobs[NUM_LIBRARIES];                    // 0x1C
    AViewportBorders *m_pViewportLines;                // 0x4C
    T2GUIElement *m_pRootElement;                  // 0x50
    TTRB *m_pTRB;                                  // 0x54
    AGUIManagerData *m_pData;                    // 0x58
};

#endif
