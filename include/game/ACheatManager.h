#ifndef GAME_ACHEATMANAGER_H
#define GAME_ACHEATMANAGER_H

#include "game/AInputButtons.h"
#include "game/AInputManager2.h"
#include "game/TStaticSingleton.h"
#include "toshi/T2Array.h"

// The cheats (0x13C bytes), kept in lbl_801350EC: whether each is found and
// whether it is on, and the codes on the pad for the debug functions. Code in
// game/ACheatManager.cpp.
class ACheatManager : public TStaticSingleton<ACheatManager> {
public:
    enum {
        NUM_CONTROLLERS = 2,
        MAX_KEYS = 10,
        NUM_BUTTONS = 8,
        NUM_HOLD_BUTTONS = 1,
        NUM_CHEATS = 5
    };

    struct Cheat {
        TUINT32 m_uiCode;                           // 0x0: what the entered code gives
        TINT m_iText;                               // 0x4: the number of its name's text
        TBOOL m_bFound;                             // 0x8
        void (*m_fnSet)(TINT a_iValue, TINT a_iCheat); // 0xC
        TINT (*m_fnGet)(TINT a_iCheat);             // 0x10
    };

    ACheatManager();
    ~ACheatManager();

    void InitButtons();
    void InitHoldButtons();
    // Whether the pad's codes work.
    void Enable(TBOOL a_bEnable, TBOOL a_bUnk);
    void Update();
    // Runs the function of the code that a_raiKeys ends with, if any.
    void CheckCodes(const T2Array<TINT, MAX_KEYS> &a_raiKeys, TINT a_iPos, TINT a_iController);
    void Clear();
    TBOOL UpdateHoldButtons();
    void InitCheats();
    // Which are found: a bit for each.
    void SetFoundFlags(TINT a_iFlags);
    void SetFound(TINT a_iCheat, TBOOL a_bFound);
    void SetValue(TINT a_iCheat, TINT a_iValue);
    TUINT32 GetCode(TINT a_iCheat);
    TINT GetText(TINT a_iCheat);
    TBOOL IsFound(TINT a_iCheat);
    TINT GetValue(TINT a_iCheat);

    static ACheatManager *ms_pSingleton __asm__("lbl_801350EC");

    T2Array<TINT, MAX_KEYS> m_aiKeys1; // 0x4: what the first controller pressed last,
    T2Array<TINT, MAX_KEYS> m_aiKeys2; // 0x2C: and the second
    TINT m_iPos1;                                           // 0x54: where the next goes
    TINT m_iPos2;                                           // 0x58
    TBOOL m_bEnabled;                                       // 0x5C
    TBOOL m_bUnk60;                                         // 0x60
    T2Array<AInputButtons, NUM_CONTROLLERS> m_aButtons;      // 0x64
    T2Array<AInputButtons, NUM_CONTROLLERS> m_aHoldButtons;  // 0x84: have to be held
    T2Array<TINT, NUM_BUTTONS> m_aiButtons; // 0xA4
    TINT m_aiHoldButtons[NUM_HOLD_BUTTONS];                 // 0xC4
    T2Array<TBOOL, NUM_CONTROLLERS> m_abHeld; // 0xC8
    AInputDeviceHandle m_oController;                   // 0xD0: that entered the code
    T2Array<Cheat, NUM_CHEATS> m_aCheats;                            // 0xD8
};

extern ACheatManager *lbl_801350EC __asm__("lbl_801350EC");

#endif
