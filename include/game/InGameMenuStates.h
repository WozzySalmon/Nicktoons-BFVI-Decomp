#ifndef GAME_INGAMEMENUSTATES_H
#define GAME_INGAMEMENUSTATES_H

#include "game/ABaseMenuState.h"
#include "game/AInputHelper.h"
#include "game/AGUIFadeAnimation.h"
#include "game/AGUIText.h"
#include "toshi/T2GUIRectangle.h"
#include "toshi/T2Array.h"

// The menus of a running game.

// The pause menu, with what has been found in the level. Code in
// game/AInGamePauseState.cpp.
class AInGamePauseState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    enum {
        ENTRY_Continue,
        ENTRY_BaseCamp,
        ENTRY_Audio,
        ENTRY_Controls,
        ENTRY_Autosave, // only while autosave is off
        ENTRY_Leave,

        MAX_FINDS = 10
    };

    AInGamePauseState();
    virtual ~AInGamePauseState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    // Puts the pictures on the screen and takes them away.
    void ShowFinds(TBOOL a_bShow);
    void InitQuitOption();
    void InitBaseCampOption();
    void AddBelow(T2GUIElement *a_pElement, T2GUIElement *a_pParent);
    void StartFades();

    AInputHelper m_oInput;                  // 0x15CC
    TBOOL m_bQuit;                          // 0x15EC: the last entry quits the game, or only one player leaves
    TBOOL m_bBaseCamp;                      // 0x15F0: whether the entry for the base camp works
    T2GUIElement m_oLeft;                   // 0x15F4: the pictures' two columns
    T2GUIElement m_oRight;                  // 0x1648
    T2Array<T2GUIRectangle, MAX_FINDS> m_aFinds; // 0x169C
    AGUIFadeAnimation m_oFade;                   // 0x1B4C: of the pictures and the text
    AGUIFadeAnimation m_oPauseFade;                // 0x1BC4
    AGUIText m_oHint;                   // 0x1C3C: what to do
};

// Asks before leaving the game for the main menu. Code in game/AInGameQuitState.cpp.
class AInGameQuitState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AInGameQuitState();

    AInGameQuitState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

// Asks before a player leaves a game of two. Code in game/AInGameLeaveState.cpp.
class AInGameLeaveState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AInGameLeaveState();
    virtual void OnInsertion();
    virtual void OnRemoval();

    AInGameLeaveState();
};

// Asks before going back to the base camp. Code in game/AReturnToBaseCampState.cpp.
class AReturnToBaseCampState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AReturnToBaseCampState();
    virtual ~AReturnToBaseCampState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

// Checks the memory card before autosave is turned on. Code in game/ACheckAutosaveMenuState.cpp.
class ACheckAutosaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iState
    enum {
        STATE_None,
        STATE_Start,
        STATE_Checking,
        STATE_Enabled,
        STATE_Disabled
    };

    ACheckAutosaveMenuState();
    virtual ~ACheckAutosaveMenuState();

    void SetResult(TBOOL a_bResult);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    TINT m_iState; // 0x15CC
};

// Says that autosave is now on. Code in game/AInGameEnableAutosaveState.cpp.
class AInGameEnableAutosaveState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AInGameEnableAutosaveState();
    virtual ~AInGameEnableAutosaveState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
