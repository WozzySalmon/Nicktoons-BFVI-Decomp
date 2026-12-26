#ifndef GAME_AINPUTMAP_H
#define GAME_AINPUTMAP_H

#include "toshi/T2Map.h"
#include "toshi/T2Vector.h"

// The order of the actions, and of the buttons.
struct AInputMapActionComparator {
    static TINT Compare(const TINT &a_riA, const TINT &a_riB)
    {
        if (a_riA != a_riB)
            return a_riA < a_riB ? -1 : 1;
        return 0;
    }
};

struct AInputMapButtonComparator {
    static TINT Compare(const TINT &a_riA, const TINT &a_riB) { return a_riA - a_riB; }
};

// Which buttons do what (0x10C bytes; member of AInputManager2): the buttons of
// each action in each control mode, and the text for each button. Code in
// game/AInputMap.cpp, the tables in game/AInputMapGC.cpp.
class AInputMap {
public:
    // Where the actions are looked up (AInputManager2::SetContext)
    enum {
        CONTEXT_Menu,
        CONTEXT_Unused1,
        CONTEXT_Game,
        CONTEXT_Movie,
        CONTEXT_SplashScreen,
        CONTEXT_Art,
        CONTEXT_Credits,
        CONTEXT_FrontEndMovie,
        CONTEXT_Pages,
        CONTEXT_CheatEntry
    };

    // What a button does. APlayerEntity has the ones for playing, too; 17 to 21 aren't
    // used
    enum {
        ACTION_Back,
        ACTION_Confirm,
        ACTION_Up,
        ACTION_Down,
        ACTION_Left,
        ACTION_Right,
        ACTION_Pause,
        ACTION_Status,
        ACTION_NextPage,
        ACTION_PreviousPage,
        ACTION_Swap = 11,
        ACTION_Jump,
        ACTION_Special,
        ACTION_Attack,
        ACTION_Use,
        ACTION_Join,
        ACTION_SkipMovie = 32,
        ACTION_NextPicture = 37,
        ACTION_PreviousPicture,
        ACTION_SkipFrontEndMovie,
        ACTION_SkipFrontEndMovieStart,
        ACTION_PagesLeft,
        ACTION_PagesRight,
        ACTION_Move,
        ACTION_ChooseNumber,
        ACTION_EraseNumber,
        ACTION_AcceptCode,
        ACTION_None = 48
    };

    enum { NUM_MODES = 10 };

    // The buttons of an action (TInputDeviceController's).
    typedef T2Vector<TINT, 4> Buttons;
    typedef T2Map<TINT, Buttons, AInputMapActionComparator> ActionMap;
    typedef T2Map<TINT, TINT, AInputMapButtonComparator> TextMap;

    AInputMap();
    virtual ~AInputMap();

    // The actions of a mode.
    ActionMap *GetActions(TINT a_iMode);
    // The text for the first button of an action, or -1.
    TINT GetText(ActionMap *a_pActions, TINT a_iAction);

private:
    void CreateActions();
    void CheckActions();
    void CreateTexts();

    ActionMap m_oActions0; // 0x0
    ActionMap m_oActions1; // 0x18
    ActionMap m_oActions2; // 0x30
    ActionMap m_oActions3; // 0x48
    ActionMap m_oActions4; // 0x60
    ActionMap m_oActions5; // 0x78
    ActionMap m_oActions6; // 0x90
    ActionMap m_oActions7; // 0xA8
    ActionMap m_oActions8; // 0xC0
    ActionMap m_oActions9; // 0xD8
    TextMap m_oTexts;      // 0xF0
};

#endif
