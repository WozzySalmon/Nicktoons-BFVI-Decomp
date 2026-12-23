#ifndef GAME_AENDLEVELWAITSTATE_H
#define GAME_AENDLEVELWAITSTATE_H

#include "game/AGameState.h"
#include "game/TUnk7F06FFA8.h"
#include "game/TUnk7F086C1C.h"

// What AEndLevelWaitState does at the end: EnterLevel ...
struct TUnk7F03DBF8 {
    TCHAR m_szName[0x40]; // 0x0
    TBOOL m_bQuiet;        // 0x40

    TUnk7F03DBF8();
    void Set(const TCHAR *a_szName, TBOOL a_bQuiet);
};

// ... or LoadNextLevel.
struct TUnk7F03DC3C {
    TUnk7F086C1C::Event *m_pEvent; // 0x0
    TBOOL m_bQuiet;                // 0x4

    TUnk7F03DC3C();
    void Set(TUnk7F086C1C::Event *a_pEvent, TBOOL a_bQuiet);
};

// Waits until the terrain is loaded before the next level starts (0x400 bytes).
// Code in game/Unk7F03DB88.cpp.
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
    void SetEvent(TUnk7F086C1C::Event *a_pEvent);
    void SetLevel(const TCHAR *a_szName, TBOOL a_bQuiet);
    void SetNextLevel(TUnk7F086C1C::Event *a_pEvent, TBOOL a_bQuiet);

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TUnk7F06FFA8 m_oUnk2C;   // 0x2c
    TINT m_iAction;          // 0x3a8
    TUnk7F086C1C::Event *m_pEvent; // 0x3ac
    TUnk7F03DBF8 m_oUnk3B0;  // 0x3b0
    TUnk7F03DC3C m_oUnk3F4;  // 0x3f4
    TINT m_iUnk3FC;          // 0x3fc
};

#endif
