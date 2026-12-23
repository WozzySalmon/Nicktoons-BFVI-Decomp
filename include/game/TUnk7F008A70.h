#ifndef GAME_TUNK7F008A70_H
#define GAME_TUNK7F008A70_H

#include "toshi/T2Map.h"
#include "toshi/T2Vector.h"
#include "game/TUnk80135098.h"

// What Unk7F009830 finds: whether an action was pressed and by whom.
struct TUnk7F009830Result {
    TINT m_iUnk0;
    TUnk80135098Controller m_oController;
};

// A button of an action that is watched (0x10 bytes).
struct TUnk7F009764Entry {
    enum {
        FLAG_Pressed = 1, // it went down, or it repeated
        FLAG_Down = 2,
        FLAG_Repeat = 4
    };

    void SetPressed(TBOOL a_bOn)
    {
        if (a_bOn)
            m_uiFlags |= FLAG_Pressed;
        else
            m_uiFlags &= ~FLAG_Pressed;
    }
    void SetDown(TBOOL a_bOn)
    {
        if (a_bOn)
            m_uiFlags |= FLAG_Down;
        else
            m_uiFlags &= ~FLAG_Down;
    }
    void SetRepeat(TBOOL a_bOn)
    {
        if (a_bOn)
            m_uiFlags |= FLAG_Repeat;
        else
            m_uiFlags &= ~FLAG_Repeat;
    }
    TBOOL IsFlag(TUINT8 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }

    TINT m_iButton;       // 0x0
    TUINT8 m_uiFlags;     // 0x4
    TFLOAT m_fRepeatTime; // 0x8
    TFLOAT m_fTime;       // 0xC: since it last repeated
};

struct TUnk7F009764Comparator {
    static TINT Compare(const TUINT &a_ruiA, const TUINT &a_ruiB)
    {
        if (a_ruiA != a_ruiB)
            return a_ruiA < a_ruiB ? -1 : 1;
        return 0;
    }
};

// How long a button is held until it counts again.
extern const TFLOAT g_fRepeatTime __asm__("lbl_80136AB0");

// The actions a menu waits for, with each one's buttons for each controller
// (0x20 bytes). Code in game/TUnk7F008A70.cpp and game/Unk7F00976C.cpp.
class TUnk7F008A70 {
public:
    enum {
        ANY_MODE = 11,
        // Whatever controller it is.
        PORT_Any = 3
    };

    typedef T2Vector<TUnk7F009764Entry, 4> Entries;
    typedef T2Map<TUINT, Entries, TUnk7F009764Comparator> EntryMap;

    TUnk7F008A70();
    virtual ~TUnk7F008A70();

    void Unk7F008B20();
    // Watches an action of a controller, or of both.
    void AddAction(TINT a_iAction, TINT a_iPort, TBOOL a_bRepeat, TFLOAT a_fRepeatTime);
    void Unk7F00976C(TINT a_iAction, TBOOL a_bRepeat, TFLOAT a_fRepeatTime);
    // Forgets what is pressed.
    void Unk7F008D94();
    void Unk7F008E50(TFLOAT a_fDeltaTime);
    // Whether an action was pressed on a controller, or on any.
    TBOOL IsPressed(TINT a_iAction, TINT a_iPort);
    TBOOL Unk7F0097D0(TINT a_iAction);
    TUnk7F009830Result Unk7F009830(TINT a_iAction);

private:
    // An action and a controller in one key.
    TUINT Unk7F008D74(TUINT a_uiAction, TUINT a_uiPort);
    void SplitKey(TUINT a_uiKey, TUINT &a_ruiAction, TUINT &a_ruiPort);
    void UpdateButton(TInputDevice *a_pDevice, TUnk7F009764Entry &a_rEntry);
    void UpdateEntry(TUnk7F009764Entry &a_rEntry, TINT a_iPort);

    TINT m_iMode;    // 0x0: the control mode it began in
    EntryMap m_oMap; // 0x4
};

#endif
