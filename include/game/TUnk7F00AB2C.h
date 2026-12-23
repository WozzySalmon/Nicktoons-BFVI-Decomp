#ifndef GAME_TUNK7F00AB2C_H
#define GAME_TUNK7F00AB2C_H

#include "toshi/T2Map.h"
#include "toshi/T2Vector.h"

// The order of the actions, and of the buttons.
struct TUnk7F00AB2CActionComparator {
    static TINT Compare(const TINT &a_riA, const TINT &a_riB)
    {
        if (a_riA != a_riB)
            return a_riA < a_riB ? -1 : 1;
        return 0;
    }
};

struct TUnk7F00AB2CButtonComparator {
    static TINT Compare(const TINT &a_riA, const TINT &a_riB) { return a_riA - a_riB; }
};

// Which buttons do what (0x10C bytes; member of TUnk80135098): the buttons of
// each action in each control mode, and the text for each button. Code in
// game/TUnk7F00AB2C.cpp, the tables in game/Unk7F00B400.cpp.
class TUnk7F00AB2C {
public:
    enum { NUM_MODES = 10 };

    // The buttons of an action (TInputDeviceController's).
    typedef T2Vector<TINT, 4> Buttons;
    typedef T2Map<TINT, Buttons, TUnk7F00AB2CActionComparator> ActionMap;
    typedef T2Map<TINT, TINT, TUnk7F00AB2CButtonComparator> TextMap;

    TUnk7F00AB2C();
    virtual ~TUnk7F00AB2C();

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
