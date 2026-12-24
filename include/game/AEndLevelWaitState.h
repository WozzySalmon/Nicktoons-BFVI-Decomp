#ifndef GAME_AENDLEVELWAITSTATE_H
#define GAME_AENDLEVELWAITSTATE_H

#include "game/AGameState.h"
#include "game/ALoadingText.h"
#include "game/AGameEventManager.h"

// What AEndLevelWaitState does at the end: EnterLevel ...
struct AEnterLevelAction {
    TCHAR m_szName[0x40]; // 0x0
    TBOOL m_bQuiet;        // 0x40

    AEnterLevelAction();
    void Set(const TCHAR *a_szName, TBOOL a_bQuiet);
};

// ... or LoadNextLevel.
struct ALoadNextLevelAction {
    AGameEventManager::Event *m_pEvent; // 0x0
    TBOOL m_bQuiet;                // 0x4

    ALoadNextLevelAction();
    void Set(AGameEventManager::Event *a_pEvent, TBOOL a_bQuiet);
};

// Waits until the terrain is loaded before the next level starts (0x400 bytes).
// Code in game/AEndLevelWaitState.cpp.
class AEndLevelWaitState : public AGameState {
    TDECLARE_CLASS();

public:
    AEndLevelWaitState();
    virtual ~AEndLevelWaitState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    enum ACTION {
        ACTION_LoadNextLevel,
        ACTION_EndLevel,
        ACTION_EnterLevel,
        ACTION_None
    };

    void SetAction(TINT a_iAction);
    void SetEvent(AGameEventManager::Event *a_pEvent);
    void SetLevel(const TCHAR *a_szName, TBOOL a_bQuiet);
    void SetNextLevel(AGameEventManager::Event *a_pEvent, TBOOL a_bQuiet);

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    ALoadingText m_oLoadingText;   // 0x2c
    TINT m_iAction;          // 0x3a8
    AGameEventManager::Event *m_pEvent; // 0x3ac
    AEnterLevelAction m_oEnterLevel;  // 0x3b0
    ALoadNextLevelAction m_oLoadNextLevel;  // 0x3f4
    TINT m_iOldRenderMask;          // 0x3fc
};

#endif
