#ifndef GAME_ACHEATKEY_H
#define GAME_ACHEATKEY_H

#include "game/AInputHelper.h"
#include "game/AGUIButton.h"
#include "game/AGUITable.h"
#include "toshi/T2GUIRectangle.h"
#include "toshi/T2Array.h"

// A key of the cheat screen (0x458 bytes). Code in game/ACheatKeypad.cpp.
class ACheatKey : public AGUIButton {
public:
    ACheatKey();
    virtual ~ACheatKey();
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual void SetKeyText(const TWCHAR *a_wszText);

    void Init();
    void UpdateSize();

    const AGUIFrameStyle *m_pFrameStyle; // 0x364
    T2GUIRectangle m_oOver;                   // 0x368: its picture while it is selected
    T2GUIRectangle m_oNormal;                 // 0x3E0
};

// The keys of the cheat screen, 1 to 9 (0x2830 bytes). Code in
// game/ACheatKeypad.cpp.
class ACheatKeypad : public T2GUIElement {
public:
    enum {
        NUM_ROWS = 3,
        NUM_COLUMNS = 3,
        NUM_KEYS = NUM_ROWS * NUM_COLUMNS
    };

    struct Key {
        ACheatKey m_oButton; // 0x0
        TWCHAR m_awText[2];     // 0x458
    };

    ACheatKeypad();
    virtual ~ACheatKeypad();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Init();
    void UpdateKeys();
    void UpdateInput(TFLOAT a_fDeltaTime);
    void UpdatePosition();
    void PlayMoveSound();
    void Reset();

    AGUITable m_oTable;                         // 0x54
    T2Array<Key, NUM_KEYS> m_aKeys;                // 0xC8
    TINT m_iRow;                                   // 0x2804
    TINT m_iColumn;                                // 0x2808
    AInputHelper m_oInput;                         // 0x280C
    TINT m_iPressed;                               // 0x282C: the number of the key, or -1
};

#endif
