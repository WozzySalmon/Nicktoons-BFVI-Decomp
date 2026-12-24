#ifndef GAME_ACUTSCENEBROWSERSTATE_H
#define GAME_ACUTSCENEBROWSERSTATE_H

#include "game/ABaseMenuState.h"

class AGUIMenuList;

// The menu that shows the films again (0x15D4 bytes). Code in
// game/ACutSceneBrowserState.cpp.
class ACutSceneBrowserState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ACutSceneBrowserState();
    virtual ~ACutSceneBrowserState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TBOOL IsLevelDone(const TCHAR *a_szLevel);

    // The films' data, and freeing it.
    static void LoadData();
    static void FreeData();

    // The film on a line of the list, or -1.
    TINT GetMovie(TINT a_iLine);
    // The level that must be done for a film that belongs to no level itself.
    const TCHAR *GetLevel(TINT a_iMovie);

    AGUIMenuList *m_pList;  // 0x15CC
    TBOOL m_bButtonHeld;    // 0x15D0: until it is let go of, it chooses nothing
};

#endif
